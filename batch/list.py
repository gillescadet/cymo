#Gilles Cadet (March 2010)

import os, time, fnmatch, commands, shutil, subprocess

def list_file(base_dir) :
	print "List files..."
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			print name

def script():
	list_file(".")

try:
	script()
finally:
	print "Script finished : wait 3 seconds !!!"
	time.sleep(3)