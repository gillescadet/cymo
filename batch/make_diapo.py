#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess

#DiapoScript
class DiapoScript:
	
	#__init__
	def __init__(self, diapo_name, diapo_type, diapo_title, slide_duration, has_audio, has_image):
		self.name = diapo_name
		self.title = diapo_title
		self.duration = slide_duration 
		cymo_common.ensure_dir("./export")
		archive_file = './export/' + self.name + '_' + diapo_type + '.archive.xml'
		diapo_file = './export/' + self.name + '_' + diapo_type + '.diapo.xml'
		self.archive = cymo_common.Archive(archive_file)
		self.archive.add_diapo(self.name + '_diapo_' + diapo_type, diapo_file)
		self.diapo = cymo_common.Diapo(self.name + '_diapo_' + diapo_type, diapo_file, self.title, has_audio, has_image, slide_duration > 0)
			
	#close
	def close(self):
		self.archive.close()
		self.diapo.close()
		
	def get_base_name(self, index, files): 
		if len(files):
			base_name = '%s_%02d' % (self.name, index)
		else:
			base_name = '%s' % self.name
		return base_name

	#process_images
	def process_images(self, files):
		i = 0
		for name in files:			
			infos = cymo_common.get_image_info(name)
			if infos[3] > 0:
				width = infos[0]
				heigth = infos[1]
				byte_count = infos[2]
				res_min = 5 #min of 32 pixels
				res_max = res_min
				while ((1<<res_max) < width):
					res_max += 1
				images = []
				i += 1
				image_name = self.get_base_name(i, files)
				for res in range(res_min, res_max+1):
					new_width = (1<<res)					
					new_file = './export/' + image_name + '_' + str(new_width) + '.jpg'
					cymo_common.resize_image(name, new_file, new_width)
					new_infos = cymo_common.get_image_info(new_file)					
					reduction = new_infos[2] * 100 / byte_count
					s = "%d%%\n" %  reduction
					print name, new_width, byte_count, new_infos[2], s
					if (reduction > 125):
						os.remove(new_file)
						print 'Resolution cancelled'
						break
					else:
						images.append([new_file, new_infos[0], new_infos[1], new_infos[2]])					
				self.archive.add_image(image_name + '_image', images)
				self.diapo.add_image(image_name + '_image', self.duration)

	#process_texts
	def process_texts(self, files):
		i = 0
		for name in files:			
			if cymo_common.is_text_file(name):
				print name
				i += 1
				text_name = self.get_base_name(i, files)
				file_name = './export/' + text_name + os.path.splitext(name)[1]
				shutil.copy(name, file_name)
				self.archive.add_text(text_name + '_text', file_name)
				self.diapo.add_text(text_name + '_text', self.duration)
				
	#process_videos
	def process_videos(self, files, has_audio, has_image):
		i = 0
		for name in files:			
			infos = cymo_common.get_video_info(name)
			if infos['is_valid']:
				i += 1
				video_name = self.get_base_name(i, files)
				#audios
				audios = []
				if has_audio and infos['has_audio']:
					levels = cymo_common.get_audio_convertion_levels(infos)
					for l in levels:		
						new_bitrate = l['bitrate']
						new_channels = l['channels']								
						new_samplerate = l['samplerate']
						c_str = 'mono'
						if (new_channels > 1):
							c_str = 'stereo' 
						new_file = './export/' + video_name + '_audio_%dkbs_%s_%dhz.ogv' % (new_bitrate, c_str, new_samplerate)
						print "convert to %d kbs, %d channels, %d Hz" % (new_bitrate, new_channels, new_samplerate)
						cymo_common.convert_to_audio(name, new_file, new_bitrate, new_channels, new_samplerate, self.duration)
						new_infos = cymo_common.get_video_info(new_file)
						if (new_infos['is_valid']):
							audios.append([new_file, new_infos['file_size']])
						else:					
							os.remove(new_file)
							print 'Error: audio level %d cancelled' % new_bitrate
				#videos
				videos = []
				if has_image and infos['has_video']:
					levels = cymo_common.get_video_convertion_levels(infos)
					for l in levels:		
						new_bitrate = l['bitrate']
						if len(videos) > 0 and new_bitrate > infos['file_bitrate']:
							print 'Video cancelled at level %d' % new_bitrate
							break;
						new_height = l['height']								
						new_width = l['width']
						new_file = './export/' + video_name + '_video_%dkbs_%dx%d.ogv' % (new_bitrate, new_width, new_height)
						print "convert to %d kbs, %d p, %dx%d" % (new_bitrate, l['pixel_count'], new_width, new_height)
						cymo_common.convert_to_video(name, new_file, new_bitrate, new_width, self.duration)
						new_infos = cymo_common.get_video_info(new_file)
						if (new_infos['is_valid']):
							videos.append([new_file, new_infos['video_width'], new_infos['video_height'], new_infos['file_size']])
						else:					
							os.remove(new_file)
							print 'Error: video level %d cancelled' % new_bitrate
				if len(audios) or len(videos):
					self.archive.add_video(video_name + '_video', audios, videos, infos['file_duration'])
					self.diapo.add_video(video_name + '_video', self.duration, len(audios) > 0, len(videos) > 0)

error = 0
try:
	#user input
	#diapo_unique = raw_input("Diapo unique (yes/no): ") == 'yes'
	#if not diapo_unique:
	files = cymo_common.select_files(cymo_common.get_all_files('.'), 1)
	#else:
		#files = cymo_common.get_all_files('.')
	if (files == []):		
		print 'Error: no file'
		sys.exit(1)
	diapo_prefix = raw_input("Diapo prefix: ")
	diapo_name = raw_input("Diapo name: ")
	diapo_title = raw_input("Diapo title: ")	
	slide_duration = int(raw_input("Slide duration (s): "))
	diapo_type = raw_input("Diapo type (av, audio, image, text, video): ")
	diapo_name = diapo_prefix + '_' + diapo_name   
	if not diapo_type in ['av', 'audio', 'image', 'text', 'video']:
		print "Error: unkown type " + diapo_type
		sys.exit(1)	
	#script execution
	has_audio = diapo_type in ['audio', 'av']
	has_image = diapo_type in ['av', 'image', 'text', 'video']
	script = DiapoScript(diapo_name, diapo_type, diapo_title, slide_duration, has_audio, has_image)
	if diapo_type == 'text':
		script.process_texts(files)
	elif diapo_type == 'image':
		script.process_images(files)	
	else:
		script.process_videos(files, has_audio, has_image)
	script.close()
except:
	print "Script finished on error: "
	for info in sys.exc_info():
		print info
	error = 1
finally:
	if (not error):
		print "Script finished successfully"