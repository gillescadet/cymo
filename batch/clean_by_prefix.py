#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math, re

def collect_files(base_dir, prefix):
	print 'Collecting files in: ' + base_dir
	delete_files = []
	for path, dirs, files in os.walk(base_dir):
			for name in files:
				if name.startswith(prefix):
					delete_files.append(path + '/' + name)
	return delete_files 					
		
def script():
	#user input
	prefix = raw_input("Prefix: ")
	delete_files = collect_files('.', prefix)	
	for f in delete_files:
		print ' -> '+ f
	print
	if len(delete_files) == 0:
		print 'No files to delete'
		return
	delete = raw_input('%d files to delete (yes/no): ' % len(delete_files)) == 'yes'
	if delete:
		for f in delete_files:		
			os.remove(f)
			print 'file ' + f + ' is deleted'
	else:
		print 'Deletion canceled'
	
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