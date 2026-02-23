#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math


def convert_file(f1, new_bitrate, new_channels, new_samplerate, new_duration):
	c_str = 'mono'
	if (new_channels > 1):
		c_str = 'stereo' 
	if (new_bitrate > 0):
		f2_prefix = os.path.splitext(f1)[0] + '_%dkbs_%s_%dhz' % (new_bitrate, c_str, new_samplerate)
	else: 
		f2_prefix = os.path.splitext(f1)[0] + '_%dq_%s_%dhz' % (-new_bitrate, c_str, new_samplerate)
	f2 = f2_prefix + '.ogv'	
	file_index = 1
	while (f1 == f2):
		f2 = f2_prefix + ('_%03d.ogv' % file_index)
		file_index += 1 
	cymo_common.convert_to_audio(f1, f2, new_bitrate, new_channels, new_samplerate, new_duration)

def script():
	#user input
	files = cymo_common.select_files(cymo_common.get_all_files('.'))	
	if (files == []):
		print 'No file selected'
		sys.exit(1)
	for f in files:
		infos = cymo_common.get_video_info(f)
		if infos['is_valid']:			
			cymo_common.print_video_info(infos)
			if not infos['has_audio']:
				print 'Not a audio file'
				sys.exit(1)
		else:
			print 'Not a valid audio file'
			sys.exit(1)
		automatic = raw_input("Automatic (yes/no): ") == 'yes'
		if (not automatic):
			new_bitrate = int(raw_input("New bitrate (> 0) / quality (<= 0): "))
			new_channels = int(raw_input("New channels: "))			
			new_samplerate = int(raw_input("New samplerate: "))
			new_duration = int(raw_input("New duration (0 to ignore): "))
			convert_file(f, new_bitrate, new_channels, new_samplerate, new_duration)
		else:
			new_duration = int(raw_input("New duration (0 to ignore): "))
			levels = cymo_common.get_audio_convertion_levels(infos)
			for l in levels:
				new_bitrate = l['bitrate']
				new_channels = l['channels']								
				new_samplerate = l['samplerate']
				print "convert to %d kbs, %d channels, %d Hz" % (new_bitrate, new_channels, new_samplerate)
				convert_file(f, new_bitrate, new_channels, new_samplerate, new_duration) 
				
error = 0
try:
	script()
except:
	print "Script finished on error: "
	for info in sys.exc_info():
		print info
	error = 1
finally:
	if (not error):
		print "Script finished successfully"