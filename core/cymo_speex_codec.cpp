//Gilles Cadet (November 2009)

#include "cymo_speex_codec.h"

#include "cymo_key_value_list.h"
#include "cymo_media.h"
#include "cymo_speex_codec_impl.h"

using namespace CYMO;

//SpeexCoder

SpeexCoder::SpeexCoder(const QString &name) : AudioCoder(name),
_initialised(false)
{
}

SpeexCoder::~SpeexCoder()
{
	if (_initialised)
		delete _d;

}

int SpeexCoder::encode(const MediaSound16 *in_sound, MediaCompressedSound *out_sound)
{
	if (!_initialised)
		return 0;
	Q_ASSERT_X(in_sound->pcm().size() == _d->frame_size, "SpeexCoder::encode", "bad frame size");
	const int out_size = _d->encode(in_sound->pcm().data());
	if (out_size > 0) {
		out_sound->pcm().resize(out_size);
		const int write_size = _d->write(out_sound->pcm().data(), out_size);
		Q_ASSERT_X(out_size == write_size, "SpeexCoder::encode", "bad coded size");
	}
	return out_size;
}

QString SpeexCoder::get_property(const QString &property) const
{
	return _properties.value(property, "");
}

bool SpeexCoder::set_property(const QString &property, const QString &value)
{
	if (property == "ABR") {
		_d->set_abr(value.toInt());
		_properties[property] = qNum(_d->get_abr());
	}
	else if (property == "complexity") {
		_d->set_complexity(value.toInt());
		_properties[property] = qNum(_d->get_complexity());
	}
	else if (property == "DTX") {
		_d->set_dtx(value.toInt());
		_properties[property] = qNum(_d->get_dtx());
	}
	else if (property == "VAD") {
		_d->set_vad(value.toInt());
		_properties[property] = qNum(_d->get_vad());
	}
	else if (property == "VBR") {
		_d->set_vbr(value.toInt());
		_properties[property] = qNum(_d->get_vbr());
	}
	else if (property == "quality") {
		_d->set_vbr_quality(value.toFloat());
		_properties[property] = qNum(_d->get_vbr_quality());
	}
	else
		return false;
	return true;
}

bool SpeexCoder::_initialise(const KeyValueList &keys)
{
	if (_initialised)
		return true;
	int sample_rate = keys.value("rate", "0").toFloat();
	if (sample_rate < 8000)
		sample_rate = 8000;
	_d = new SpeexCoderImpl();
	if (!_d->initialise(sample_rate)) {
		delete _d;
		return false;
	}
	_audio_format = AudioFormat(sample_rate, 1, 2);
	_properties.insert("ABR", qNum(_d->get_abr()));
	_properties.insert("complexity", qNum(_d->get_complexity()));
	_properties.insert("DTX", qNum(_d->get_dtx()));
	_properties.insert("VAD", qNum(_d->get_vad()));
	_properties.insert("VBR", qNum(_d->get_vbr()));
	_properties.insert("quality", qNum(_d->get_vbr_quality()));
	_initialised = true;
	return true;
}

int SpeexCoder::frame_size() const
{
	return _d->frame_size;
}

//SpeexDecoder

SpeexDecoder::SpeexDecoder(const QString &name) : AudioDecoder(name),
_initialised(false)
{
}

SpeexDecoder::~SpeexDecoder()
{
	if (_initialised)
		delete _d;
}

int SpeexDecoder::decode(const MediaCompressedSound *in_sound, MediaSound16 *out_sound)
{
	if (!_initialised)
		return 0;
	out_sound->pcm().resize(_d->frame_size);
	return _d->decode(in_sound->pcm().data(), in_sound->pcm().size(), out_sound->pcm().data());
}

QString SpeexDecoder::get_property(const QString &property) const
{
	if (!_initialised)
		return "";
	if (property == "activity")
		return qNum(_d->get_activity());
	return _properties.value(property, "");
}

bool SpeexDecoder::set_property(const QString &property, const QString &value)
{
	if (property == "ENH") {
		_d->set_enhancement(value.toInt());
		_properties[property] = qNum(_d->get_enhancement());
	}
	else
		return false;
	return true;
}

bool SpeexDecoder::_initialise(const KeyValueList &keys) 
{
	if (_initialised)
		return true;
	int sample_rate = keys.value("rate", "0").toFloat();
	if (sample_rate < 8000)
		sample_rate = 8000;
	_d = new SpeexDecoderImpl();
	if (!_d->initialise(sample_rate)) {
		delete _d;
		return false;
	}
	_audio_format = AudioFormat(sample_rate, 1, 2);
	_properties.insert("ENH", qNum(_d->get_enhancement()));
	_initialised = true;
	return true;
}

int SpeexDecoder::frame_size() const
{
	return _d->frame_size;
}

//SpeexPreprocessor

SpeexPreprocessor::SpeexPreprocessor(const QString &name) : AudioPreprocessor(name),
_initialised(false)
{
}

SpeexPreprocessor::~SpeexPreprocessor()
{
	if (_initialised)
		delete _d;
}

bool SpeexPreprocessor::preprocess(MediaSound16 *inout_sound)
{
	if (!_initialised)
		return true;
	if (_activities.isEmpty())
		return true;
	return _d->preprocess(inout_sound->pcm().data()) > 0 || !_d->get_vad();
}

void SpeexPreprocessor::suppress_echo(const MediaSound16 *captured_sound, const MediaSound16 *played_sound, MediaSound16 *filtered_sound)
{
	if (!_initialised)
		return;
	filtered_sound->pcm().resize(_frame_size);
	_d->suppress_echo(captured_sound->pcm().data(), played_sound->pcm().data(), filtered_sound->pcm().data());
}

int SpeexPreprocessor::frame_size() const
{
	return _frame_size;
}

QString SpeexPreprocessor::get_property(const QString &property) const
{
	return _properties.value(property, "");
}

bool SpeexPreprocessor::set_property(const QString &property, const QString &value)
{
	if (property == "AGC") {
		_d->set_agc(value.toInt());
		_properties[property] = qNum(_d->get_agc());
	}
	else if (property == "denoise") {
		_d->set_denoise(value.toInt());
		_properties[property] = qNum(_d->get_denoise());
	}
	else if (property == "dereverb") {
		_d->set_dereverb(value.toInt());
		_properties[property] = qNum(_d->get_dereverb());
	}
	else if (property == "echo_residual_suppresssion") {
		_d->set_echo_residual_suppresssion(value.toInt());
		_properties[property] = qNum(_d->get_echo_residual_suppresssion());
	}
	else if (property == "VAD") {
		_d->set_vad(value.toInt());
		_properties[property] = qNum(_d->get_vad());
	}
	else 
		return false;
	if (value.toInt())
		_activities.insert(property);
	else
		_activities.remove(property);
	return true;
}

bool SpeexPreprocessor::_initialise(const KeyValueList &keys) 
{
	if (_initialised)
		return true;
	_frame_size = keys.value("frame_size", "0").toInt();
	if (_frame_size <= 0)
		return false;
	int sample_rate = keys.value("rate", "0").toFloat();
	if (sample_rate < 8000)
		sample_rate = 8000;
	_d = new SpeexPreprocessorImpl();
	if (!_d->initialise(_frame_size, sample_rate)) {
		delete _d;
		return false;
	}
	_audio_format = AudioFormat(sample_rate, 1, 2);
	_properties.insert("AGC", qNum(_d->get_agc()));
	_properties.insert("denoise", qNum(_d->get_denoise()));
	_properties.insert("dereverb", qNum(_d->get_dereverb()));
	_properties.insert("echo_residual_suppresssion", qNum(_d->get_echo_residual_suppresssion()));
	_properties.insert("VAD", qNum(_d->get_vad()));
	for (KeyValueList::const_iterator it = _properties.begin(); it != _properties.end(); ++it)
		if (it.value().toInt())
			_activities.insert(it.key());
	_initialised = true;
	return true;
}