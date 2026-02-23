#Gilles Cadet (March 2010)

import sys, os, time, fnmatch, commands, shutil, subprocess, math, re

def transform_file(in_file) :
	out_file, ext = os.path.splitext(in_file)
	out_file = out_file + ".htm"
	print "Converting " + in_file + " to " + out_file  + "..."
	cmd = "xalan.exe"
	arg = " -a -o " + out_file + " -t " + in_file
	print cmd + arg
	subprocess.call(cmd + arg)
	
def transform_files(base_dir) :
	print "List files..."
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			if name.endswith(".xml"):
				transform_file(name)
				#print name

def script():
	transform_files(".")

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