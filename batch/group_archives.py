#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	archive_prefix = raw_input("Archive prefix: ")	
	files = cymo_common.get_all_files('.')
	group_files = []
	for f in files:
			if (f.startswith(archive_prefix)):
				group_files.append(f)
				print ' -> ' + f
	archive_name = raw_input("Archive name: ")
	archive_file = archive_name + '.archive.xml'
	archive = cymo_common.Archive(archive_file)
	for f in group_files:
		archive.add_include(f)
	archive.close()
	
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