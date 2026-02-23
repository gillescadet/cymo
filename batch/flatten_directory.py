#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	source_dir = raw_input("Source directory: ")	
	target_dir = raw_input("Target directory: ")
	cymo_common.ensure_dir('./' + target_dir)
	for path, dirs, files in os.walk('./' + source_dir):
		for name in files:
			f = path + '/' + name
			print 'Copy ' + f 
			shutil.copy(f, './' + target_dir + '/' + name)
				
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