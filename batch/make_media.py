#Gilles Cadet (July 2009)

import cymo_common
import os, time, fnmatch, commands, shutil, subprocess, sys

def copy2dir(f, d) :
	print "Copying " + f + " to " + d
	shutil.copy(f, d)
	
def dispatch_scene_files(source_dir, target_dir):
	print "Making directories..."
	cymo_common.ensure_dir(target_dir + "/media")
	cymo_common.ensure_dir(target_dir + "/media/materials")
	cymo_common.ensure_dir(target_dir + "/media/models")
	cymo_common.ensure_dir(target_dir + "/media/scenes")
	cymo_common.ensure_dir(target_dir + "/media/textures")
	print "Dispatch files..."
	for path, dirs, files in os.walk(source_dir):
		if (path != source_dir): 
			break
		for name in files:
			f = path + '/' + name
			ext = os.path.splitext(name)[1]
			if ext == '.material': 
				copy2dir(f, target_dir + "/media/materials")
			elif ext == '.mesh' or ext == '.skeleton': 
				copy2dir(f, target_dir + "/media/models")
			elif ext == '.scene': 
				copy2dir(f, target_dir + "/media/scenes")
		 	elif ext in ['.bmp', '.png', '.jpg', '.jpeg', '.tga']: 
			 	copy2dir(f, target_dir + "/media/textures")
			#else:
				#print 'Unkown extension ' + ext + ' for ' + name

def dispatch_media_files(source_dir, target_dir):
	print "Making directories..."
	cymo_common.ensure_dir(target_dir + "/media")
	cymo_common.ensure_dir(target_dir + "/media/archives")
	cymo_common.ensure_dir(target_dir + "/media/diapos")
	cymo_common.ensure_dir(target_dir + "/media/html")	
	cymo_common.ensure_dir(target_dir + "/media/images")
	cymo_common.ensure_dir(target_dir + "/media/videos")
	print "Dispatch files..."
	for path, dirs, files in os.walk(source_dir):
		if (path != source_dir): 
			break
		for name in files :
			f = path + '/' + name
			ext = os.path.splitext(name)[1]
			if fnmatch.fnmatch(name, '*.archive.xml'): 
				copy2dir(f, target_dir + "/media/archives")
			elif fnmatch.fnmatch(name, '*.diapo.xml'): 
				copy2dir(f, target_dir + "/media/diapos")
			elif ext in ['.htm', '.html', '.txt']: 
				copy2dir(f, target_dir + "/media/html")
			elif ext in ['.bmp', '.png', '.jpg', '.jpeg', '.tga']: 
				copy2dir(f, target_dir + "/media/images")						
			elif ext == '.ogv': 
				copy2dir(f, target_dir + "/media/videos")
			#else:
				#print 'Unkown extension ' + ext + ' for ' + name

def script():
	source_dir = './' + raw_input("Source directory: ")
	target_dir = os.environ["CYMO_SRC"] + "/debug"
	print "Target directory: %s" % target_dir
	asset_type = raw_input("Asset type (scene/media): ")
	if asset_type == 'scene':
		dispatch_scene_files(source_dir, target_dir)
	elif asset_type == 'media':
		dispatch_media_files(source_dir, target_dir)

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