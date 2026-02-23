//Gilles Cadet (October 2009)

//NullClip
NullClip::NullClip(const QString &type_name, bool need_audio, bool need_video) : MediaClip(type_name, need_audio, need_video)
{
}

NullClip::~NullClip()
{
}

void NullClip::flush()
{
	set_status(MCS_FLUSHING);
}

void NullClip::pause()
{
	set_status(MCS_PAUSED);
}

void NullClip::play()
{
	set_status(MCS_PLAYING);
}

void NullClip::stop()
{
	set_status(MCS_STOPPED);
	seek(0.0f);
}

void NullClip::seek(float position)
{
	set_position(position);
}

void NullClip::add_playback_time(float elapsed_time)
{
	set_position(position() + elapsed_time);
}

float NullClip::last_buffered_position()
{
	return position();
}

void NullClip::set_playback_time(float playback_time)
{
	set_position(playback_time);
}

float NullClip::duration()
{
	return 0.0f;
}

float NullClip::position()
{
	return 0.0f;
}

bool NullClip::has_audio() const
{
	return _need_audio;
}

bool NullClip::has_video() const
{
	return _need_video;
}

void NullClip::initialise(DataStream *stream, float buffer_duration)
{
}

bool NullClip::is_processable() const 
{ 
	return false; 
}

MediaSound16 *NullClip::get_next_sound(float tmin = 0.000f, float tmax = 0.250f)
{
}

MediaFrame *NullClip::get_next_frame(float tmin = -0.010f, float tmax = 0.005f)
{
}

bool NullClip::playback_ready() const
{
}

void NullClip::release_sound(MediaSound16 *sound)
{
}

void NullClip::release_frame(MediaFrame *frame)
{
}

void NullClip::clear()
{
}

bool NullClip::process()
{
	Q_ASSERT_X(false, "NullClip::process", "not supported");
	return false;
}

void NullClip::process_initialisation()
{
	Q_ASSERT_X(false, "NullClip::process_initialisation", "not supported");
}

void NullClip::process_seek()
{
	Q_ASSERT_X(false, "NullClip::process_seek", "not supported");
}