#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	files = cymo_common.get_all_files('.')
	ogv_files = []
	seek_table_files = []
	for f in files:
		file_ext = os.path.splitext(f)
		file = file_ext[0] 
		ext = file_ext[1]
		if (ext == '.ogv'):
			ogv_files.append(f)
		if (ext == '.seek_table'):
			seek_table_files.append(file)
	no_seek_table = 0
	for ogv in ogv_files:
		print "Check " + ogv + ": "
		if ogv in seek_table_files:
			print " -> OK"
		else:
			no_seek_table += 1
			print " -> NO SEEK TABLE"
	if no_seek_table == 0:
		print "All seek tables are already built."
		return
	print "Need to build %d seek tables." % no_seek_table
	print "Use directly make_seek_table command with archive name"
	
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