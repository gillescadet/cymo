#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math, re

def collect_files(base_dir, media_files, archive_files):
	print 'Collecting files in: ' + base_dir
	for path, dirs, files in os.walk(base_dir):
			if path != base_dir:
			 	break
			for name in files:
				if name in media_files:
					print 'Doublon: ' + name
					print ' -1: ' + media_files[name] 
					print ' -2: ' + path
				else:
					media_files[name] = path
				if fnmatch.fnmatch(name, '*.archive.xml') or fnmatch.fnmatch(name, '*.archive'): 
					archive_files.append(path + '/' + name)
			for sub_dir in dirs:
				if sub_dir != '.svn':
					collect_files(base_dir + '/' + sub_dir, media_files, archive_files)
					
def analyse_archive(archive, media_files):
	print 'Analysing archive: ' + archive
	f = open(archive, 'r')
	new_text = ''
	updated = 0
	line = f.readline()
	while (line != ''):		
		urls = re.findall('url="[^\"]+"', line)
		if (len(urls) > 1):
			print 'Warning: many urls on same line in archive ' + archive
			print ' -> line: ' + line
		for url in urls:
			path_and_file_name = os.path.split(re.findall('url="([^\"]+)"', url)[0])
			path = path_and_file_name[0]
			file_name = path_and_file_name[1]
			if (file_name == ''): #ignore no file
				continue
			if (path.startswith('http')): #ignore web url
				continue
			if (path.startswith('cymo')): #ignore cymo streaming
				continue
			if (file_name.startswith('www')): #ignore web url
				continue
			if (file_name in media_files):
				if (media_files[file_name] != path):				
					print 'Info: file "' + file_name + '" is relocated to ' + media_files[file_name] 
					new_url = 'url="' + media_files[file_name] + '/' + file_name + '"'
					print ' -> old line: ' + line
					line = line.replace(url, new_url)
					print ' -> new line: ' + line				
					updated += 1
			else:
				print 'Warning: file "' + file_name + '" does not exist'
				print ' -> line: ' + line
		new_text += line
		line = f.readline()
	f.close()
	if (updated):
		f = open(archive, 'w')
		f.write(new_text)
		f.close
	return updated
			
def script():
	#user input
	media_dir = './' + raw_input("Media dir: ")
	media_files = dict()	
	archive_files = []
	collect_files(media_dir, media_files, archive_files)
	updated_archives = []
	for archive in archive_files:
		updated = analyse_archive(archive, media_files)
		if updated:
			updated_archives.append([archive, updated])
	for updated_archive in updated_archives:
		  print '%d urls are relocated in archive %s' % (updated_archive[1], updated_archive[0]) 
	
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