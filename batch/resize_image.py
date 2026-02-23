#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	e_from = raw_input("Extension from:");
	e_to = raw_input("Extension to:");
	new_width = raw_input("New width:");
	files = cymo_common.get_all_files('.')
	f_froms = []
	for f in files:
			if f.endswith(e_from):
				print f
				f_froms.append(f)
	if raw_input("Continue (yes/no):") == 'yes':
		for f1 in f_froms:
			f2 = os.path.splitext(f1)[0] + e_to
			print "Convert %s -> %s" % (f1, f2)
			cymo_common.resize_image(f1, f2, new_width)
	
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