//Gilles Cadet (August 2009)

#include "cymo_ogg_clip_impl.h"
#include "cymo_ogg_clip.h"
#include "cymo_data_stream.h"
#include "cymo_media.h"
#include "cymo_media_pool.h"

#include <float.h>
#include <limits.h>

#include <QtDebug>

//#define CUSTOM_VORBIS_GRANULEPOS
#define CUSTOM_THEORA_GRANULEPOS

//#define THEORA_FAST_DECODE
//#define THEORA_BEST_DECODE
#define THEORA_NORMAL_DECODE

//#define DEBUG_OGG_CLIP_IMPL

using namespace CYMO;

OggClipImpl::OggClipImpl(bool need_audio, bool need_video, DataStream *stream, float max_buffer_duration, int audio_frame_size) : 
_max_header_page_to_read(20),
_need_audio(need_audio),
_need_video(need_video),
_stream(stream),
_max_buffer_duration(max_buffer_duration),
_audio_frame_size(audio_frame_size),
_make_seek_table(false),
_seek_table_ready(false),
_muted(false),
_duration(0.0f),
_theora_buffer_duration(0.0f),
_vorbis_buffer_duration(0.0f)
{
	has_theora = 0;
	has_vorbis = 0;
	_dropped_theora = 0;
	_dropped_vorbis = 0;
	_sleep_duration = 0.0f;
	playback_speed = 1;
	_playback_time = 0;
	_playback_offset = 0;
	theora_buffer_filled = false;
	vorbis_buffer_filled = false;
	real_time.start();
	_loop_count = 0;
	_partial_sound = NULL;
}

OggClipImpl::~OggClipImpl()
{
	_clear_decoded_frames();
	_clear_decoded_sounds();
	clear_seek_table();
	_stream->close();
}

int OggClipImpl::process_read_headers()
{
	ogg_page og;
	//check for theora and vorbis header packets
	while (!_end_of_header && _page_count < _max_header_page_to_read) { 
		if (!_read_from_stream()) {
			if (_stream->eos())
				break; //nothing more
			return 0; //come back later
		}
		while (ogg_sync_pageout(&_oy, &og) > 0) { //is there one page ?							
			_page_count++;			
			if (!ogg_page_bos(&og)) { //is this a mandated initial header? If not, stop parsing					
				_queue_page(&og); // don't leak the page; get it into the appropriate stream
				_end_of_header = true;
				break;
			}
			//_stream_seek0_offset += og.header_len + og.body_len; //ignore theses pages
			ogg_stream_state test;
			ogg_stream_init(&test, ogg_page_serialno(&og));
			int err = ogg_stream_pagein(&test, &og);
			Q_ASSERT_X(err == 0, "OggClipImpl::process_read_headers", "ogg stream page in failure");
			ogg_packet op;
			int ret;
			if (ret = ogg_stream_packetout(&test, &op)) {
				if (ret < 0) {
					qWarning("Error parsing Theora stream headers; corrupt stream?");
					return -1;
				}					
				if (_need_video & !has_theora && theora_decode_header(&_ti, &_tc, &op) >= 0) { //identify the codec: try theora
					memcpy(&_to, &test, sizeof(test));
					has_theora = 1;
				}
				else if (_need_audio && !has_vorbis && vorbis_synthesis_headerin(&_vi, &_vc, &op) >= 0) { //try vorbis
					memcpy(&_vo, &test, sizeof(test));
					has_vorbis = 1;
				}
				else //whatever it is, we don't care about it
					ogg_stream_clear(&test);
			}
		}
	}
	//check
	if (!has_theora && !has_vorbis)
		return -1;
	//we're expecting more header packets
	while (1) { 
		int ret;
		ogg_packet op;
		//look for further theora headers
		while (has_theora && has_theora < 3 && (ret = ogg_stream_packetout(&_to, &op))) {
			if (ret < 0) {
				qWarning("Error parsing Theora stream headers; corrupt stream?");
				return -1;
			}
			if (theora_decode_header(&_ti, &_tc, &op) < 0) {
				qWarning("Error parsing Theora stream headers; corrupt stream?");
				return -1;
			}
			has_theora++;
		}
		//look for more vorbis header packets
		while (has_vorbis && has_vorbis < 3 && (ret = ogg_stream_packetout(&_vo, &op))) {
			if (ret < 0) {
				qWarning("Error parsing Vorbis stream headers; corrupt stream?");
				return -1;
			}
			if (vorbis_synthesis_headerin(&_vi, &_vc, &op)) {
				qWarning("Error parsing Vorbis stream headers; corrupt stream?");
				return -1;
			}
			has_vorbis++;
		}
		if ((!has_theora || has_theora == 3) && (!has_vorbis || has_vorbis == 3)) break;
		// The header pages/packets will arrive before anything else we
		//care about, or the stream is not obeying spec */
		if (ogg_sync_pageout(&_oy, &og) > 0) _queue_page(&og); // demux into the appropriate stream
		else {
			if (!_read_from_stream()) { /* someone needs more data */
				if (_stream->eos()) {
					qWarning("End of file while searching for codec headers");
					return -1;
				}
				return 0; //come back later			
			}
		}
	}
	if (!has_theora) { //reset partial setup
		theora_comment_clear(&_tc);
		theora_info_clear(&_ti);
	}
	if (!has_vorbis){ //reset partial setup
		vorbis_comment_clear(&_vc);
		vorbis_info_clear(&_vi);
	}
	// queue any remaining pages from data we buffered but that did not contain headers
	while (ogg_sync_pageout(&_oy, &og) > 0) 
		_queue_page(&og);
	return 1;
};

void OggClipImpl::init_headers()
{
	//OGG
	ogg_sync_init(&_oy);		
	//Theora
	has_theora = 0;
	theora_comment_init(&_tc);
	theora_info_init(&_ti);
	memset(&_to, 0, sizeof(_to));
	memset(&_td, 0, sizeof(_td));
	//Vorbis
	has_vorbis = 0;
	vorbis_comment_init(&_vc);
	vorbis_info_init(&_vi);
	memset(&_vo, 0, sizeof(_vo));
	memset(&_vd, 0, sizeof(_vd));
	memset(&_vb, 0, sizeof(_vb));
	//state vars
	_end_of_header = false;	
	_page_count = 0;
	//_stream_seek0_offset = 0;
}

void OggClipImpl::clear_headers()
{
	theora_comment_clear(&_tc);
	theora_info_clear(&_ti);
	if (has_theora) {
		ogg_stream_clear(&_to);	
		has_theora = 0;
	}
	vorbis_comment_clear(&_vc);
	vorbis_info_clear(&_vi);
	if(has_vorbis){
		ogg_stream_clear(&_vo);			
		has_vorbis = 0;
	}
	ogg_sync_clear(&_oy);
}

void OggClipImpl::clear_vorbis()
{
	vorbis_block_clear(&_vb);
	vorbis_dsp_clear(&_vd);
}

void OggClipImpl::clear_theora()
{
	theora_clear(&_td);
}

void OggClipImpl::init_theora()
{
	theora_decode_init(&_td, &_ti);
	video_format = VideoFormat(_ti.fps_denominator, _ti.fps_numerator, QSize(_ti.frame_width, _ti.frame_height));
#ifdef DEBUG_OGG_CLIP_IMPL
	char str[256];
	sprintf(str, "Ogg logical stream %lX is Theora v%d.%d.%d, %dx%d, %.02f fps video",
		_to.serialno, _ti.version_major, _ti.version_minor, _ti.version_subminor,
		_ti.width, _ti.height, (float)_ti.fps_numerator/_ti.fps_denominator);
	qDebug() << str;
	switch(_ti.pixelformat)
	{
	case OC_PF_420: qDebug("Pixel format 4:2:0 video"); break;
	case OC_PF_422: qDebug("Pixel format 4:2:2 video"); break;
	case OC_PF_444: qDebug("Pixel format 4:4:4 video"); break;
	case OC_PF_RSVD:
	default:
		qDebug("UNKNOWN Chroma sampling!");
		break;
	}
	sprintf(str, "Encoded frame content is %dx%d with %dx%d offset",
		_ti.frame_width, _ti.frame_height, _ti.offset_x, _ti.offset_y);
	switch(_ti.colorspace)
	{
	case OC_CS_UNSPECIFIED: /* nothing to report */ break;
	case OC_CS_ITU_REC_470M:
		qDebug("Encoder specified ITU Rec 470M (NTSC) color.");
		break;
	case OC_CS_ITU_REC_470BG:
		qDebug("Encoder specified ITU Rec 470BG (PAL) color.");
		break;
	default:
		qDebug() << "warning: encoder specified unknown colorspace " + qNum(_ti.colorspace);
		break;;
	}
#endif
	//fast decoding	
#if	defined(THEORA_FAST_DECODE)
#ifdef DEBUG_OGG_CLIP_IMPL
	qDebug("info: fast decoding");
#endif
	int pp_level = 0;
	theora_control(&_td, TH_DECCTL_SET_PPLEVEL, &pp_level, sizeof(pp_level));
#elif defined(THEORA_BEST_DECODE)
#ifdef DEBUG_OGG_CLIP_IMPL
	qDebug("info: best decoding");
#endif
	int pp_level;
	theora_control(&_td, TH_DECCTL_GET_PPLEVEL_MAX, &pp_level, sizeof(pp_level));
	theora_control(&_td, TH_DECCTL_SET_PPLEVEL, &pp_level, sizeof(pp_level));
#elif defined(THEORA_NORMAL_DECODE)
#ifdef DEBUG_OGG_CLIP_IMPL
	qDebug("info: normal decoding");
#endif
	int pp_level = 2;
	theora_control(&_td, TH_DECCTL_SET_PPLEVEL, &pp_level, sizeof(pp_level));
#endif	
	_theora_frame_pos = -1;
	_theora_granule_shift = theora_granule_shift(&_ti);
	_theora_granule_mask = (1 << _theora_granule_shift) - 1;
	_theora_rate = (float)_ti.fps_numerator / _ti.fps_denominator;	
}

void OggClipImpl::init_vorbis()
{
	vorbis_synthesis_init(&_vd, &_vi);
	if (_audio_frame_size > 0)
		_max_sample_in_block = _audio_frame_size;
	else
		_max_sample_in_block = __max(1, _vi.rate * 100 / 1000); //env. 100 ms
	audio_format = AudioFormat(_vi.rate, _vi.channels, 2);
#ifdef DEBUG_OGG_CLIP_IMPL
	char str[256];
	sprintf(str, "Ogg logical stream %lX is Vorbis v%d, %d Hz / %d channels",
		_vo.serialno, _vi.version, _vi.rate, _vi.channels);
	qDebug() << str;
#endif
	vorbis_block_init(&_vd, &_vb);
	_vorbis_granulepos = 0;
#ifdef DEBUG_OGG_CLIP_IMPL
	char str[256];
	sprintf(str, "Ogg logical stream %lX is Vorbis, %d channel(s), %ld Hz audio.", _vo.serialno, _vi.channels, _vi.rate);
	qDebug() << str;
#endif
}

void OggClipImpl::_queue_page(ogg_page *og)
{
	if (ogg_page_bos(og))
		return;
	if (has_theora && ogg_page_serialno(og) == _to.serialno) {
#if defined(CUSTOM_THEORA_GRANULEPOS)
		if (has_theora >= 3 && _theora_frame_pos < 0) { //custom track of the frame pos (do not use theora_granule_* stuff)
			const ogg_int64_t gp = ogg_page_granulepos(og);
			if (gp > 0) {				
				const int last_key_frame = gp >> _theora_granule_shift;
				const int last_key_frame_distance = gp & _theora_granule_mask;
				const int packet_count = ogg_page_packets(og);
				const int pageno = ogg_page_pageno(og);
				_theora_frame_pos = last_key_frame + last_key_frame_distance - packet_count;
			}
		}
#endif
		int err = ogg_stream_pagein(&_to, og);
		Q_ASSERT_X(err == 0, "OggClipImpl::_queue_page", "ogg theora stream page in failure");
	}
	if (has_vorbis && ogg_page_serialno(og) == _vo.serialno) {
#if defined(CUSTOM_VORBIS_GRANULEPOS)
		if (has_vorbis >= 3 && _vorbis_granulepos == 0) { 
			const ogg_int64_t gp = ogg_page_granulepos(og);
			if (gp > 0)
				_vorbis_granulepos = gp;
		}
#endif
		int err = ogg_stream_pagein(&_vo, og);
		Q_ASSERT_X(err == 0, "OggClipImpl::_queue_page", "ogg vorbis stream page in failure");
	}
}

int OggClipImpl::_read_from_stream()
{
	char *buffer = ogg_sync_buffer(&_oy, 4096);
	const int byte_count = _stream->read(buffer, 4096);
	ogg_sync_wrote(&_oy, byte_count);
	return byte_count;
}

void OggClipImpl::_yuv2rgb_420(yuv_buffer &yuv, unsigned char *image, const QSize &image_size)
{
	const int bytes_per_color = 4;
	const int bytes_per_line = image_size.width() * bytes_per_color;
	const float cf[] = {1.402, 0.34414, 0.71414, 1.772};
	const int ci[] = {cf[0] * (1<<16), cf[1] * (1<<16), cf[2] * (1<<16), cf[3] * (1<<16)};
	for (int y = 0; y < image_size.height(); y++) {
		unsigned char *img_line = image + bytes_per_line * y;
		unsigned char *y_line = yuv.y + y * yuv.y_stride;
		const int Y = y >> 1;
		unsigned char *u_line = yuv.u + Y * yuv.uv_stride;
		unsigned char *v_line = yuv.v + Y * yuv.uv_stride;
		for (int x = 0; x < image_size.width(); x++) {
			const int X = x >> 1;
			const int &Y = y_line[x] << 16;
			const int &Cr = u_line[X] - 128;
			const int &Cb = v_line[X] - 128;
			const int r = Y + ci[0] * Cr;
			const int g = Y - ci[1] * Cb - ci[2] * Cr;
			const int b = Y + ci[3] * Cb;
			img_line[0] = (__max(0, __min(0xFFFFFF, r))) >> 16;
			img_line[1] = (__max(0, __min(0xFFFFFF, g))) >> 16;
			img_line[2] = (__max(0, __min(0xFFFFFF, b))) >> 16;
			img_line += bytes_per_color;
		}
	}
}

inline int OggClipImpl::_float2short_pcm(const float &sample) 
{
	int val;
	if (sample < 0.0f) {
		val = sample * 32767.f - 0.5f;
		val = __max(val, -32768);
	}
	else {
		val = sample * 32767.f + 0.5f;
		val = __min(val, 32767);
	}
	return val;
}

void OggClipImpl::get_stats(OggClipStats &stats)
{
	QMutexLocker l(&mutex);
#if 0
	stats.real_time = real_time.elapsed() * 0.001f;
	stats.loop_count = _loop_count;
#else
	stats.real_time = 0.0f;
	stats.loop_count = 0;
#endif
	stats.playback_time = playback_time();
	stats.playback_speed = playback_speed;	
	stats.dropped_video_count = _dropped_theora;
	stats.dropped_audio_count = _dropped_vorbis;
	stats.decoded_video_min_time = decoded_frames.isEmpty() ? 0.0f : decoded_frames.head()->position();
	stats.decoded_video_max_time = decoded_frames.isEmpty() ? 0.0f : decoded_frames.last()->position();
	stats.decoded_video_count = decoded_frames.size();
	stats.decoded_audio_min_time = decoded_sounds.isEmpty() ? 0.0f : decoded_sounds.head()->position();
	stats.decoded_audio_max_time = decoded_sounds.isEmpty() ? 0.0f : decoded_sounds.last()->position() + decoded_sounds.last()->duration();
	stats.decoded_audio_count = decoded_sounds.size();
}

void OggClipImpl::update_theora_buffer_duration()
{
	if (decoded_frames.isEmpty()) _theora_buffer_duration = 0.0f;
	else _theora_buffer_duration = decoded_frames.last()->position() - decoded_frames.first()->position();
}

void OggClipImpl::update_vorbis_buffer_duration()
{
	if (decoded_sounds.isEmpty()) _vorbis_buffer_duration = 0.0f;
	else _vorbis_buffer_duration = decoded_sounds.last()->position() + decoded_sounds.last()->duration() - decoded_sounds.first()->position();
}

float OggClipImpl::last_buffered_position()
{
	float audio_pos = FLT_MAX, video_pos = FLT_MAX;
	if (has_vorbis) {
		if (!decoded_sounds.isEmpty())
			audio_pos = decoded_sounds.last()->position() + decoded_sounds.last()->duration();
		else
			audio_pos = playback_time();
	}
	if (has_theora) {
		if (!decoded_frames.isEmpty())
			video_pos = decoded_frames.last()->position();
		else
			video_pos = playback_time();
	}
	return __min(audio_pos, video_pos);
}

void OggClipImpl::_process_theora(MediaPool *media_pool, ogg_packet &op)
{
#if defined(CUSTOM_THEORA_GRANULEPOS)
	if (_theora_frame_pos == -1)
		_theora_frame_pos = 0;
	const ogg_int64_t packet_no = op.packetno;
	const ogg_int64_t frame_pos = _theora_frame_pos++;
	const float frame_time = frame_pos / _theora_rate;
	const bool is_key_frame = theora_packet_iskeyframe(&op);
#else
	const ogg_int64_t frame_granulepos = _td.granulepos;
	const ogg_int64_t frame_pos = theora_granule_frame(&_td, frame_granulepos);
	const float frame_time = frame_pos / ((float)_ti.fps_numerator / _ti.fps_denominator);
#endif
	if (frame_time < playback_time() - 0.015f) 
		_dropped_theora++; //qDebug("Drop video: " + qNum(frame_pos)); //drop
	else { //decode
		//get a frame
		MediaFrame *f = media_pool->get_frame(QSize(_ti.frame_width, _ti.frame_height), (float)_ti.fps_numerator / _ti.fps_denominator, frame_pos);
		//decode data
		yuv_buffer yuv;
		theora_decode_YUVout(&_td, &yuv);
		switch(_ti.pixelformat)
		{
		case OC_PF_420: _yuv2rgb_420(yuv, f->image(), f->image_size()); break;
		default:
			if (frame_pos == 0)
				qCritical() << "Not supported pixel format " + qNum(_ti.pixelformat);
			break;
		}		
		mutex.lock();		
		//garbage
		while (!decoded_frames.isEmpty() && decoded_frames.head()->position() < playback_time() - 0.015f) 
			decoded_frames.dequeue()->_release();
		//register decoded frame
		decoded_frames.enqueue(f);
		update_theora_buffer_duration();
		if (_theora_buffer_duration >= _max_buffer_duration) 
			theora_buffer_filled = true;
		theora_started();
		mutex.unlock();
	}
}

void OggClipImpl::_process_vorbis(MediaPool *media_pool, float **pcm, int sample_count)
{
#if defined(CUSTOM_VORBIS_GRANULEPOS)
	const ogg_int64_t sound_pos = _vorbis_granulepos;
#else
	if (_vd.granulepos >= 0)
		_vorbis_granulepos = _vd.granulepos;
	const ogg_int64_t sound_pos = _vorbis_granulepos;				
#endif
	const float sound_time = sound_pos / (float)_vi.rate;
	const float sound_duration = sample_count / (float)_vi.rate;
	if (sound_time + sound_duration < playback_time()) 
		_dropped_vorbis++; //qDebug("Drop audio: " + qNum(sound_pos)); //drop
	else { //break by _max_sample_in_block
		for (int sample_added = 0, sample_done; sample_added < sample_count; sample_added += sample_done) {
			//get a partially filled decoded sound or a free sound, else create it
			MediaSound16 *s = _partial_sound;
			if (!s) {
				s = media_pool->get_sound16(_vi.channels, _vi.rate, sound_pos + sample_added);
				_partial_sound = s;
			}
			sample_done = __min(sample_count - sample_added, _max_sample_in_block - s->pcm().size() / s->channel_count());
			//convert to 16b pcm data						
			for (int sample_id = 0; sample_id < sample_done; sample_id++)
				for (int channel_id = 0; channel_id < _vi.channels; channel_id++)
					s->pcm().append(_float2short_pcm(pcm[channel_id][sample_id + sample_added]));
			if (s->pcm().size() / s->channel_count() < _max_sample_in_block) //not full
				continue;
			_partial_sound = NULL; //ignore this in the next last loop
			mutex.lock();
			//garbage
			while (!decoded_sounds.isEmpty() && decoded_sounds.head()->position() + decoded_sounds.head()->duration() < playback_time()) 
				decoded_sounds.dequeue()->_release();
			//register decoded sound
			decoded_sounds.enqueue(s);
			update_vorbis_buffer_duration();
			if (_vorbis_buffer_duration >= _max_buffer_duration) 
				vorbis_buffer_filled = true;
			vorbis_started();
			mutex.unlock();
		}
	}
}

bool OggClipImpl::process(MediaPool *media_pool, bool &end_reached) //could be called from another thread
{
	ogg_packet op;	
	end_reached = false;
	bool busy = false;
	bool need_data = false;
	_loop_count++;	
	if (has_theora) { //theora decoder
		if (!theora_buffer_filled || _theora_buffer_duration < _max_buffer_duration) { //it's time to do some theora
			busy = true;
			if (ogg_stream_packetout(&_to, &op) > 0) { // theora is one in, one out...
				if (theora_decode_packetin(&_td, &op) == 0)
					_process_theora(media_pool, op);
				//else it's strange
			}
			else 
				need_data = true;
		}
		else 
			theora_started();
	}	
	if (has_vorbis && !_muted) { //vorbis decoder
		if (!vorbis_buffer_filled || _vorbis_buffer_duration < _max_buffer_duration) { //it's time to do some vorbis
			busy = true;
			int sample_count;
			float **pcm;		
			if ((sample_count = vorbis_synthesis_pcmout(&_vd, &pcm)) > 0) { //there's pending audio	
				_process_vorbis(media_pool, pcm, sample_count);
				//mark as read
				vorbis_synthesis_read(&_vd, sample_count);
				_vorbis_granulepos += sample_count;
			}
			else { // no pending audio; is there a pending packet to decode?
				if (ogg_stream_packetout(&_vo, &op) > 0) {
					if (vorbis_synthesis(&_vb, &op) == 0) 
						vorbis_synthesis_blockin(&_vd, &_vb);
				}
				else need_data = true;
			}
		}
		else 
			vorbis_started();
	}
	const float clip_duration = duration();
	if (clip_duration > 0.0f && playback_time() + _max_buffer_duration >= clip_duration && //quick check
		last_buffered_position() + 0.001f >= clip_duration) { //precise check
			end_reached = true;
			return false;
	}
	if (need_data) { //no data yet for somebody. Grab another page.
		if (!_read_from_stream()) {
			if (_stream->eos()) {
				theora_buffer_filled = has_theora;
				vorbis_buffer_filled = has_vorbis;
				end_reached = true;
			}
			busy = false;
		}
		else {
			ogg_page og;
			while (ogg_sync_pageout(&_oy, &og) > 0) {
				const int page_no = ogg_page_pageno(&og);
				_queue_page(&og);
			}
		}
	}				
	return busy;
}

int OggClipImpl::_position2seek(float position)
{
	if (_seek_table_ready) { //use prebuilded seek positions
		_best_seek = 0;
		for (int i = 0; i < _seek_positions.size(); i++) {
			if (position < _seek_positions[i]->t) //previous seek is the best position
				break;
			_best_seek = _seek_positions[i]->p;
		}
		return _best_seek;
	}
	if (_best_seek < 0) {
		//_seek_p0 = _stream_seek0_offset;
		_seek_p0 = 0;
		_seek_p1 = _stream->size();
		//_best_seek = _stream_seek0_offset;
		_best_seek = 0;
		if (position < 0.25f || _seek_p1 == 0 || (_seek_p1 - _seek_p0) <= 128) 
			return _best_seek;
	}
#if 0
	const size_t pm = (_seek_p0 + _seek_p1) / 2;
#else
	size_t pm = (_seek_p0 + _seek_p1) / 2;
#endif
	_stream->seek(pm);
	ogg_sync_reset(&_oy);		
	if (!_read_from_stream()) {
		if (_stream->eos()) {
			qDebug() << "[OggClipImpl::_position2seek] best seek @ " + qNum(_best_pos) + " s";
			return _best_seek;
		}
		return -1; //need more data
	}
	ogg_page og;
#if 0
	ogg_sync_pageseek(&_oy, &og);
#else
	int np;
	do { //avance to exact page position
		np = ogg_sync_pageseek(&_oy, &og);
		if (np < 0) //skip -np bytes
			pm += -np;
		else if (np == 0) { //need more data
			if (!_read_from_stream()) {
				if (_stream->eos()) {
					qDebug() << "[OggClipImpl::_position2seek] best seek @ " + qNum(_best_pos) + " s";
					return _best_seek;
				}
				return -1; //need more data
			}
		}
	} while (np <= 0);
	if (pm >= _seek_p1) {
		qDebug() << "[OggClipImpl::_position2seek] best seek @ " + qNum(_best_pos) + " s";
		return _best_seek;
	}
#endif
	float t_kf = has_theora ? FLT_MAX : 0.0f;
	float t_pcm = has_vorbis ? FLT_MAX : 0.0f;
	while (__max(t_kf, t_pcm) == FLT_MAX) { //sync out page until we get an ogg time
		if (ogg_sync_pageout(&_oy, &og) <= 0)  { //need more data
			if (!_read_from_stream()) {//end of stream
				if (_stream->eos()) {
					qDebug() << "[OggClipImpl::_position2seek] best seek @ " + qNum(_best_pos) + " s";
					return _best_seek;
				}
				return -1; //need more data
			}
		}
		else if (ogg_page_granulepos(&og) > 0) { //is granulepos informative?
			if (t_kf == FLT_MAX && ogg_page_serialno(&og) == _to.serialno) { //compute theora key frame time
				if ((ogg_page_granulepos(&og) & _theora_granule_mask) < ogg_page_packets(&og)) { //is key frame in this page?
					const int page_no = ogg_page_pageno(&og);
					t_kf = ((ogg_page_granulepos(&og) >> _theora_granule_shift) - 1) / _theora_rate;
				}
			}
			if (t_pcm == FLT_MAX && ogg_page_serialno(&og) == _vo.serialno) //compute vorbis pcm ending time
				t_pcm = ogg_page_granulepos(&og) / (float)_vi.rate;
		}
#if 0
		else //not valid page
			pm += og.body_len + og.header_len;
#endif
	}
	//approach ogg time
	const float t_ogg = __max(t_kf, t_pcm);
	if (position < t_ogg) _seek_p1 = pm;
	else { //we are after the ogg time: seems to be good
		if (position - t_ogg < 0.25f) {
			qDebug() << "[OggClipImpl::_position2seek] good pos @ " + qNum(t_ogg) + " s";
			return pm; //it's quite good
		}
		_best_seek = pm; //for safety
		_best_pos = t_ogg;
		_seek_p0 = pm;
	}			
	if ((_seek_p1 - _seek_p0) <= 1024) {
		qDebug() << "[OggClipImpl::_position2seek] best seek @ " + qNum(_best_pos) + " s";
		return _best_seek;
	}
	return -1; //need more data
}


void OggClipImpl::seek0(float position)
{
	init_seek(position);
	_stream->seek(0, SEEK_SET);
	//resync ogg
	ogg_sync_reset(&_oy);
	finalize_seek();
}

void OggClipImpl::init_seek(float position)
{
	//QTime bench;
	//bench.start();
	//reset data and flags
	if (position <= 0.0f) position = 0.0f;	
	_playback_time = 0;
	_playback_offset = position;
	has_theora &= 3;
	has_vorbis &= 3;
	_clear_decoded_frames();
	_clear_decoded_sounds();
	theora_buffer_filled = false;
	vorbis_buffer_filled = false;
	_theora_buffer_duration = 0.0f;
	_vorbis_buffer_duration = 0.0f;
	_seek_pos = -1;
	_best_seek = -1;
	_best_pos = 0.0f;
	_make_seek_table = false;
}

bool OggClipImpl::process_seek()
{
	if (_make_seek_table) {
		if (!process_build_seek_table())
			return false;
		_make_seek_table = false;
		_seek_table_ready = true;		
		init_seek(_playback_offset);
	}
	if (_seek_pos < 0) {
		_seek_pos = _position2seek(_playback_offset);
		if (_seek_pos < 0) 
			return false; //need more data
#ifdef DEBUG_OGG_CLIP_IMPL
		qDebug() << "[OggClipImpl::process_seek] seek @ " + 
			qNum(_playback_offset) + " s / " +
			qNum(_seek_pos) + " bytes";
#endif
		_stream->seek(_seek_pos, SEEK_SET);
		//resync ogg
		ogg_sync_reset(&_oy);
	}	
#if 0
	//synch
	int np;
	do { //load all data needed for this page
		ogg_page og;
		np = ogg_sync_pageseek(&_oy, &og);
		//Q_ASSERT_X(np >= 0, "OggClipImpl::finalize_seek", "bad ogg page seek");
		if (np == 0) { //need more data
			if (!_read_from_stream()) {
				if (_stream->eos())					
					return true;
				return false; //need more data
			}
		}
	} while (np <= 0);
#endif
	return true;
}

void OggClipImpl::finalize_seek()
{
	//reset streams
	if (has_theora) {
		ogg_stream_reset(&_to);
		clear_theora();
		init_theora();
	}
	if (has_vorbis) {
		ogg_stream_reset(&_vo);
		clear_vorbis();
		init_vorbis();
	}
	ogg_page og;
	while (ogg_sync_pageout(&_oy, &og) > 0) {
		const int page_no = ogg_page_pageno(&og);
		_queue_page(&og);
	}
	//qDebug() << "Seek @" + qNum(position, 'f', 1) + " in " + qNum(bench.elapsed()) + " ms";
}

void OggClipImpl::init_build_seek_table()
{	
	_seek_table_state.seek_pos = 0;
	_seek_table_state.theora_first_page = true;
	_seek_table_state.theora_last_begin_pos = 0;
	_seek_table_state.theora_begin_pos = 0;
	_seek_table_state.theora_last_pos = INT_MAX;
	_seek_table_state.theora_last_t = 0.0f;
	_seek_table_state.vorbis_first_page = true;
	_seek_table_state.vorbis_begin_pos = 0;
	_seek_table_state.vorbis_last_pos = INT_MAX;
	_seek_table_state.vorbis_last_t = 0.0f;
	_seek_table_state.max_time = 0.0f;
	_stream->seek(0);	
	ogg_sync_reset(&_oy);	
	clear_seek_table();
	_make_seek_table = true;	
}

bool OggClipImpl::process_build_seek_table()
{
	//Parse
	OggSeekTableState &sts = _seek_table_state;
	if (!_read_from_stream()) { //no data available
		if (_stream->eos()) { //ok, end of stream reached
			add_seek_table_key(_stream->size(), sts.max_time);
			return true;
		}
		return false;
	}	
	ogg_page og;
	for (; ogg_sync_pageout(&_oy, &og) > 0; sts.seek_pos += og.header_len + og.body_len) { //for all pages
		if (ogg_page_bos(&og)) //skip this begin pages
			continue;			
		bool new_event = false;
		if (has_theora && ogg_page_serialno(&og) == _to.serialno) { //is theora page	
			const int np = ogg_page_packets(&og);
			if (!np && ogg_page_continued(&og)) { //skip empty pages
				if (sts.theora_first_page) {
					sts.theora_last_begin_pos = sts.theora_begin_pos;
					sts.theora_begin_pos = sts.seek_pos;
					sts.theora_first_page = false;
				}
				continue;
			}
			if (_seek_table_state.theora_first_page) {
				sts.theora_last_begin_pos = sts.theora_begin_pos;
				sts.theora_begin_pos = sts.seek_pos;
			}
			else
				sts.theora_first_page = true;
			const ogg_int64_t gp = ogg_page_granulepos(&og);
			if (gp > 0)  {
				const int last_key_frame = gp >> _theora_granule_shift;
				const int last_key_frame_distance = gp & _theora_granule_mask;
				const float frame_tmax = (last_key_frame + last_key_frame_distance) / _theora_rate;
				sts.max_time = __max(sts.max_time, frame_tmax);
				if (last_key_frame_distance < np) { //is key frame in this page?
					const int pageno = ogg_page_pageno(&og);
					//Gilles Cadet (August 2009): this is a trick, theora seems to need the page preceding the key frame page
					//sts.theora_last_pos = sts.theora_begin_pos;			
					sts.theora_last_pos = sts.theora_last_begin_pos;
					sts.theora_last_t = (last_key_frame - 1) / _theora_rate;
#ifdef DEBUG_OGG_CLIP_IMPL
					qDebug() << "New Key Frame @ " + qNum(sts.theora_last_pos) + " bytes, " + qNum(sts.theora_last_t) + " s";
#endif
					new_event = true;
				}
			}
		}
		if (has_vorbis && ogg_page_serialno(&og) == _vo.serialno) { //is vorbis page
			const int np = ogg_page_packets(&og);
			if (!np && ogg_page_continued(&og)) { //skip empty pages
				if (sts.vorbis_first_page) {
					sts.vorbis_begin_pos = sts.seek_pos;
					sts.vorbis_first_page = false;
				}
				continue;
			}
			if (_seek_table_state.vorbis_first_page)
				sts.vorbis_begin_pos = sts.seek_pos;
			else
				sts.vorbis_first_page = true;
			const ogg_int64_t gp = ogg_page_granulepos(&og);
			if (gp > 0) {
				const float sound_time = gp / (float)_vi.rate;
				sts.max_time = __max(sts.max_time, sound_time);
				sts.vorbis_last_pos = sts.vorbis_begin_pos;
				sts.vorbis_last_t = sound_time;
				new_event = true;
			}
		}
		if (new_event) {			
			const int event_pos = __min(sts.theora_last_pos, sts.vorbis_last_pos);
			const float event_t = __max(sts.theora_last_t, sts.vorbis_last_t);
			add_seek_table_key(event_pos, event_t);
		}
	}
	return false;
}

int OggClipImpl::get_seek_table_count()
{
	return _seek_table_ready ? _seek_positions.count() : 0;
}

void OggClipImpl::get_seek_table_key(int index, int &pos, float &time)
{
	pos = _seek_positions[index]->p;
	time = _seek_positions[index]->t;
}

void OggClipImpl::add_seek_table_key(int pos, float time)
{
	if (_seek_positions.isEmpty() || pos > _seek_positions.last()->p) {
		if (_seek_positions.size() >= 2) {
			OggSeekPos *s_before_last = *(_seek_positions.end()-2);
			OggSeekPos *s_last = *(_seek_positions.end()-1);
			if (time == s_last->t || s_last->t - s_before_last->t < 0.5) { //udpate last pos
				s_last->p = pos;
				s_last->t = time;	
#ifdef DEBUG_OGG_CLIP_IMPL
				qDebug() << "Update Seek Position @ " + qNum(pos) + " bytes, " + qNum(time) + " s";
#endif
				return;
			}
		}
		_seek_positions.append(new OggSeekPos(pos, time));
#ifdef DEBUG_OGG_CLIP_IMPL
		qDebug() << "New Seek Position @ " + qNum(pos) + " bytes, " + qNum(time) + " s";
#endif
	}
}

void OggClipImpl::clear_seek_table()
{
	qDeleteAll(_seek_positions);
	_seek_positions.clear();
	_seek_table_ready = false;
}

void OggClipImpl::mark_seek_table_ready()
{
	if (_seek_positions.size())
		_seek_table_ready = true;
}

float OggClipImpl::duration()
{
	if (_duration > 0.0f)
		return _duration;
	if (_seek_table_ready)
		return _seek_positions.last()->t;
	if (has_theora)
		return (_ti.target_bitrate >> 3) * _stream->size();
	return 0.0f;
}

void OggClipImpl::_clear_decoded_frames()
{
	while (!decoded_frames.isEmpty()) 
		decoded_frames.dequeue()->_release();
}

void OggClipImpl::_clear_decoded_sounds()
{
		while (!decoded_sounds.isEmpty()) 
			decoded_sounds.dequeue()->_release();
		if (_partial_sound) {
			_partial_sound->_release();
			_partial_sound = NULL;
		}
}

void OggClipImpl::mute(bool mute)
{
	if (mute != _muted) {
		QMutexLocker l(&mutex);
		has_vorbis &= 3;
		_clear_decoded_sounds();
		vorbis_buffer_filled = false;
		_vorbis_buffer_duration = 0.0f;
		_muted = mute;
	}
}

void OggClipImpl::set_duration(float duration)
{
	if (duration > 0.0f)
		_duration = duration;
}