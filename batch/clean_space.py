#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	files = cymo_common.get_all_files('.')
	for f in files:
			f2 = f.replace(' ', '_')
			if f != f2:
					os.rename(f, f2)
					print f + ' -> ' + f2
	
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