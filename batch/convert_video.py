#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math


def convert_file(f1, new_bitrate, new_width, new_duration):
	if (new_bitrate > 0):
		f2_prefix = os.path.splitext(f1)[0] + '_%dkbs_%dp' % (new_bitrate, new_width)
	else: 
		f2_prefix = os.path.splitext(f1)[0] + '_%dq_%dp' % (-new_bitrate, new_width)
	f2 = f2_prefix + '.ogv'	
	file_index = 1
	while (f1 == f2):
		f2 = f2_prefix + ('_%03d.ogv' % file_index)
		file_index += 1 
	cymo_common.convert_to_video(f1, f2, new_bitrate, new_width, new_duration)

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
			if not infos['has_video']:
				print 'Not a video file'
				sys.exit(1)
		else:
			print 'Not a valid video file'
			sys.exit(1)
		automatic = raw_input("Automatic (yes/no): ") == 'yes'
		if (not automatic):
			new_bitrate = int(raw_input("New bitrate (> 0) / quality (<= 0): "))
			new_width = int(raw_input("New width: "))			
			new_duration = int(raw_input("New duration (0 to ignore): "))
			convert_file(f, new_bitrate, new_width, new_duration)
		else:
			new_duration = int(raw_input("New duration (0 to ignore): "))
			levels = cymo_common.get_video_convertion_levels(infos)
			for l in levels:
				new_bitrate = l['bitrate']
				pixel_count = l['pixel_count']								
				new_width = l['width']
				new_height = l['height']
				print "convert to %d kbs, %d p, %dx%d" % (new_bitrate, pixel_count, new_width, new_height)
				convert_file(f, new_bitrate, new_width, new_duration) 
				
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