#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess

def identify(base_dir) :
	print "Identifying files..."
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			print name
			if cymo_common.is_text_file(name):
				print '\t=> text'
			elif cymo_common.is_video_file(name):
					infos = cymo_common.get_video_info(name)
					cymo_common.print_video_info(infos)
			else:
				infos = cymo_common.get_image_info(name)			
				if (infos[3]):
					print '\t=> image %dx%d, %d bytes' % (infos[0], infos[1], infos[2])
				else:
					print '\t=> unknown'

def script():
	identify(".")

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