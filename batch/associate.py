#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess

def associate(base_dir, main_ext, second_ext) :
	print "Associating files..."
	main_files = []
	second_files = []
	for path, dirs, files in os.walk("."):
		if (path != "."): break
		for name in files :
			ext = os.path.splitext(name)[1]
			if (ext == main_ext):
				main_files.append(name)
			elif (ext == second_ext):
				second_files.append(name)
				
	if (len(main_files) > len(second_files)):
		print 'Error: There is more main files'
		return
		
	if (len(main_files) < len(second_files)):
		print 'Error: There is more second files'
		return
		
	associations = []
	for i in range(len(main_files)):
		associations.append(['', ''])
	for i, f in enumerate(main_files):
		associations[i][0] = f
	for i, f in enumerate(second_files):
		associations[i][1] = f
		
	for a in associations:
		print a[0] + " <- " + a[1]
		
	good_order = raw_input("Is order OK (y/n)? ")
	if (good_order == 'y'):
		for a in associations:
			print shutil.copy(a[1], os.path.splitext(a[0])[0] + second_ext)

def script():
	main_ext = raw_input("Main extension: ")
	second_ext = raw_input("Second extension: ")
	associate('.', main_ext, second_ext)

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