#Gilles Cadet (March 2010)

import sys, os, time, fnmatch, commands, shutil, subprocess

def my_rename(f1, f2) :
	print "Renaiming " + f1 + " to " + f2
	shutil.move(f1, f2)

def prefix_file(base_dir, prefix) :
	print "Prefix files..."
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			my_rename(name, prefix + name)
			
def unprefix_file(base_dir, prefix) :
	print "Unprefix files..."
	l = len(prefix)
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			if (name.startswith(prefix)):
				my_rename(name, name[l:len(name)])

def script():
	prefix = raw_input("Prefix: ")
	undo = raw_input("Undo (y/n): ")
	if (undo == 'y'):
		unprefix_file(".", prefix)
	else:
		prefix_file(".", prefix)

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