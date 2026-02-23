#Gilles Cadet (March 2010)

import sys, os, time, fnmatch, commands, shutil, subprocess, json, math

IMAGE_MAGICK_BIN = os.environ['IMAGE_MAGICK_BIN']
FFMPEG2THEORA = os.environ['FFMPEG2THEORA']

#Archive
class Archive:
	
	#__init__
	def __init__(self, file_name):
		self.file = open(file_name, "w")
		self.file.write('<?xml version="1.0" encoding="UTF-8"?>\n')
		self.file.write('<archives>\n')
	
	#close
	def close(self):
		self.file.write('</archives>\n')
		self.file.close()
	
	#add_diapo
	def add_diapo(self, diapo_name, diapo_file):
		self.file.write('\t<archive name="%s" type="Diapo">\n' % diapo_name)
		self.file.write('\t\t<item url="%s" mime="xml/diapo"/>\n' % diapo_file)
		self.file.write('\t</archive>\n')
		
	#add_include
	def add_include(self, include_file):
		self.file.write('\t<include url="%s"/>\n' % include_file)
		
	#add_image
	def add_image(self, image_name, image_files):
		self.file.write('\t<archive name="%s" type="Image">\n' % image_name)
		for image_file in image_files:
			self.file.write('\t\t<item url="%s" mime="image/jpeg" width="%d" height="%d" byte_count="%d"/>\n' % (image_file[0], image_file[1], image_file[2], image_file[3]))
		self.file.write('\t</archive>\n')
		
	#add_text
	def add_text(self, text_name, text_file):
		self.file.write('\t<archive name="%s" type="Text">\n' % text_name)
		self.file.write('\t\t<item url="%s" mime="text/html"/>\n' % text_file)
		self.file.write('\t</archive>\n')
		
	#add_video
	def add_video(self, video_name, audio_files, video_files, video_duration):
		self.file.write('\t<archive name="%s" type="Clip">\n' % video_name)
		self.file.write('\t\t<property name="duration" value="%ds"/>\n' % video_duration)
		for audio_file in audio_files:
			self.file.write('\t\t<item url="%s" mime="Ogg Vorbis" byte_count="%d"/>\n' % (audio_file[0], audio_file[1]))
		for video_file in video_files:
			self.file.write('\t\t<item url="%s" mime="Ogg Theora" width="%d" height="%d" byte_count="%d"/>\n' % (video_file[0], video_file[1], video_file[2], video_file[3]))
		self.file.write('\t</archive>\n')
		
#Diapo
class Diapo:

	#__init__
	def __init__(self, diapo_name, file_name, diapo_title, has_audio, has_image, repeat):
		self.file = open(file_name, "w")
		self.file.write('<?xml version="1.0" encoding="UTF-8"?>\n')
		if has_audio: 
			audio = 'yes' 
		else: 
			audio = 'no'
		if has_image: 
			image = 'yes' 
		else: 
			image = 'no'
		self.file.write('<diapo name="%s" version="1.0" title="%s" audio="%s" image="%s">\n' \
			% (diapo_name, diapo_title, audio, image))
		self.file.write('\t<scenario>\n')
		if repeat:
			self.file.write('\t\t<program sequence="s1" count="0"/>\n')
		else:
			self.file.write('\t\t<program sequence="s1"/>\n')				
		self.file.write('\t</scenario>\n')
		self.file.write('\t<sequence name="s1">\n')

	#close
	def close(self):
		self.file.write('\t</sequence>\n')
		self.file.write('</diapo>\n')
		self.file.close()
		
	#add_image
	def add_image(self, image_name, image_duration):
		if image_duration > 0:
			self.file.write('\t\t<media ressource="%s" duration="%ds"/>\n' % (image_name, image_duration))
		else:
			self.file.write('\t\t<media ressource="%s"/>\n' % (image_name))
		
	#add_text
	def add_text(self, text_name, text_duration):
		if text_duration:
			self.file.write('\t\t<media ressource="%s" duration="%ds"/>\n' % (text_name, text_duration))
		else:
			self.file.write('\t\t<media ressource="%s"/>\n' % (text_name))
		
	#add_video
	def add_video(self, video_name, video_duration, has_audio, has_image):
		if has_audio: 
			audio = 'yes' 
		else: 
			audio = 'no'
		if has_image: 
			image = 'yes' 
		else: 
			image = 'no'
		self.file.write('\t\t<media ressource="%s" duration="%ds" audio="%s" image="%s"/>\n' \
			% (video_name, video_duration, audio, image))

#Screen
class Screen:
	
	#__init__
	def __init__(self, file_name):
		self.file = open(file_name, "w")
		self.file.write('<?xml version="1.0" encoding="UTF-8"?>\n')
		self.file.write('<screens>\n')
	
	#close
	def close(self):
		self.file.write('</screens>\n')
		self.file.close()
	
	#add_diapo
	def add_screen(self, name, entity, ressource):
		self.file.write('\t<screen name="%s" entity="%s" ressource="%s"/>\n' % (name, entity, ressource))

#is_text_file
def is_text_file(f) :
	return os.path.splitext(f)[1].lower() in ['.htm','.html','.txt','.xml']
	
#is_video_file
def is_video_file(f) :
	return os.path.splitext(f)[1].lower() in ['.avi', '.ogv', '.mov', '.mpg', '.mpeg', '.mp3', '.mp4', '.wav', '.wmv']
	
#get_image_info
def get_image_info(f) :
	if is_text_file(f) or is_video_file(f):
		return [0, 0, 0, 0]
	cmd = IMAGE_MAGICK_BIN + '/identify.exe'
	args = ['-format', '"%w %h %b %C " ', f]
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	try:
		p = subprocess.Popen([cmd, args], stdout=subprocess.PIPE)		
		if (p.wait() > 0):	
			return [0, 0, 0, 0]
	except:
		return [0, 0, 0, 0]		
	infos = p.communicate()[0].split(' ')
	#print infos
	#print f, infos[3] 
	is_image = 1
	if (infos[3] == 'Undefined'):
		is_image = 0 
	return [int(infos[0]), int(infos[1]), int(infos[2]), is_image]
	
#resize_image
def resize_image(f1, f2, new_width) :
	cmd = IMAGE_MAGICK_BIN + '/convert.exe'
	args = []
	args += ['-resize', str(new_width)]
	#args += ['-depth', '32']
	args += ['-type', 'TrueColor'] #avoid grayscale images
	args += [f1, f2]
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	p = subprocess.Popen([cmd, args])
	p.wait()
	
#resize_image
def convert_image(f1, f2) :
	cmd = IMAGE_MAGICK_BIN + '/convert.exe'
	args = []
	#args += ['-resize', str(new_width)]
	#args += ['-depth', '32']
	args += ['-type', 'TrueColor'] #avoid grayscale images
	args += [f1, f2]
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	p = subprocess.Popen([cmd, args])
	p.wait()
	
#ensure_dir
def ensure_dir(d):
    if not os.path.exists(d):
        os.makedirs(d)
    
#get_all_files
def get_all_files(base_dir):
	all_files = []
	for path, dirs, files in os.walk(base_dir):
		if (path != base_dir): 
			break
		for name in files :
			all_files.append(name)
	return all_files

#select_files
def select_files(files, multi=0, text=''):
	if not len(text):
		text = "Choose a file: "
	selected_files = []
	if files == []:
		return selected_files
	while (1):
		print "  0 -> (cancel)"
		for i, f in enumerate(files):
				num = "%2d" % (i+1)
				if f in selected_files:
					num = " *"
				print " %s -> %s" % (num, f)		
		selected = int(raw_input(text))-1
		if selected < 0 or selected >= len(files):
			return selected_files 
		if files[selected] in selected_files:
			print "File already selected: " + files[selected]
		else: 
			selected_files.append(files[selected])
			print "Selected file: " + files[selected]
		if not multi:
			break;
	return selected_files
	
#convert_video
def convert_to_video(f1, f2, bitrate, new_width, duration):
	cmd = FFMPEG2THEORA
	args = [] 
	if (bitrate > 0):
		args.extend(['--videobitrate', str(bitrate)])
	else:
		args.extend(['--videoquality', str(-bitrate)])
	args.extend(['--width', str(new_width)])
	if (duration > 0):
		args.extend(['--endtime', str(duration)]) 
	args.extend(['--noaudio'])
	args.extend(['--keyint', '25'])
	args.extend(['-o', f2])
	args.extend(['--optimize'])
	args.extend(['--no-skeleton'])
	args.extend(['-v', '0'])
	args.extend([f1])
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	p = subprocess.Popen([cmd, args])
	p.wait()
	print ''
	
#convert_audio
def convert_to_audio(f1, f2, bitrate, channels, samplerate, duration):
	cmd = FFMPEG2THEORA 
	args = [] 
	if (bitrate > 0):
		args.extend(['--audiobitrate', str(bitrate)])
	else:
		args.extend(['--audioquality', str(-bitrate)])
	args.extend(['--channels', str(channels)])
	args.extend(['--samplerate', str(samplerate)])
	if (duration > 0):
		args.extend(['--endtime', str(duration)]) 
	args.extend(['--novideo'])
	args.extend(['-o', f2])
	args.extend(['--optimize'])
	args.extend(['--no-skeleton'])
	args.extend([f1])
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	p = subprocess.Popen([cmd, args])
	p.wait()
	print ''
	
#get_video_info
def get_video_info(f):
	d = dict()
	d['is_valid'] = 0
	if not is_video_file(f):
		return d
	cmd = FFMPEG2THEORA
	args = ['--info', f]
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	try:
		p = subprocess.Popen([cmd, args], stdout=subprocess.PIPE)		
		if (p.wait() > 0):	
			return d
	except:
		return d
	infos = json.loads(p.communicate()[0])
	if ('bitrate' in infos) and ('duration' in infos) and ('size' in infos): #get file infos 
		d['file_bitrate'] = infos['bitrate']
		d['file_duration'] = infos['duration']
		d['file_size'] = infos['size']
	else:
		return d
	d['has_video'] = 0
	if ('video' in infos) and len(infos['video']): #get video infos
		vd = infos['video'][0]
		if ('width' in vd and 'height' in vd):			
			d['video_width'] = vd['width']
			d['video_height'] = vd['height']
			d['has_video'] = 1
			d['is_valid'] = 1
	d['has_audio'] = 0
	if ('audio' in infos) and len(infos['audio']): #get audio infos
		ad = infos['audio'][0]
		if ('samplerate' in ad):			
			d['audio_samplerate'] = ad['samplerate']
			d['has_audio'] = 1
			d['is_valid'] = 1
	return d
	
#print_video_info
def print_video_info(infos):
	if infos['is_valid']:
		if infos['has_audio'] and infos['has_video']: 
			print '\t=> audio/video %dx%d, %d kb/s, %d Hz' % (int(infos['video_width']), int(infos['video_height']), int(infos['file_bitrate']), int(infos['audio_samplerate']))
		elif infos['has_video']:
			print '\t=> video only %dx%d, %d kb/s' % (int(infos['video_width']), int(infos['video_height']), int(infos['file_bitrate']))
		else:
			print '\t=> audio only %d Hz, %d kb/s' % (int(infos['audio_samplerate']), int(infos['file_bitrate']))
	else:
		print 'Not a valid video file'
		
#get_video_convertion_levels
def get_video_convertion_levels(infos):
	levels = []
	image_ratio = float(infos['video_width']) / infos['video_height']
	for kbs in [10, 50, 100, 200, 400, 600]:
		new_bitrate = kbs
		pixel_count = 1000 * kbs / 4								
		new_width = int(math.sqrt(pixel_count * image_ratio) + 3) & ~3
		new_height = int(new_width / image_ratio)
		level = dict()
		level['bitrate'] = new_bitrate 
		level['pixel_count'] = pixel_count
		level['width'] = new_width
		level['height'] = new_height
		levels.append(level)
	return levels

#get_audio_convertion_levels
def get_audio_convertion_levels(infos):
	levels = []
	for kbs in [64]:
		new_bitrate = kbs
		new_channels = 1
		new_samplerate = 44100
		if (new_samplerate > infos['audio_samplerate']):
			new_samplerate = infos['audio_samplerate']
		level = dict()
		level['bitrate'] = new_bitrate 
		level['channels'] = new_channels
		level['samplerate'] = new_samplerate
		levels.append(level)
	return levels
	
#make_seek_table
def make_seek_table(f1, f2):
	cmd = FFMPEG2THEORA
	args = [] 
	if (bitrate > 0):
		args.extend(['--videobitrate', str(bitrate)])
	else:
		args.extend(['--videoquality', str(-bitrate)])
	args.extend(['--width', str(new_width)])
	if (duration > 0):
		args.extend(['--endtime', str(duration)]) 
	args.extend(['--noaudio'])
	args.extend(['--keyint', '25'])
	args.extend(['-o', f2])
	args.extend(['--optimize'])
	args.extend(['--no-skeleton'])
	args.extend(['-v', '0'])
	args.extend([f1])
	for i, a in enumerate(args):
		args[i] = args[i] + ' '
	p = subprocess.Popen([cmd, args])
	p.wait()
	print ''
	