#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math

def script():
	#user input
	diapo_prefix = raw_input("Diapo prefix: ")	
	diapo_dir = raw_input("Diapo directory: ")
	files = cymo_common.get_all_files(diapo_dir)
	diapo_files = []
	for f in files:
		if (f.startswith(diapo_prefix)):
			diapo_files.append(f)
			print ' -> ' + f
	if raw_input('Continue (yes/no)') != 'yes':
		return
	screen_file = diapo_prefix + '.screen.xml'
	screen = cymo_common.Screen(screen_file)
	for f in diapo_files:
		n = f.split('.')
		if len(n) >= 1:
			t = n[0].split('_')
			#print t
			if (len(t) >= 4):
				type = t[len(t)-1]
				if type in ['av', 'audio', 'image', 'text', 'video']:
					diapo = ''
					entity = ''
					for i in xrange(0, len(t)-1):
						diapo += t[i] + '_'
						if i < 4:
							entity += t[i] + '_'
					diapo += 'diapo_' + type
					entity +=  type
					print 'Diapo: ' + diapo, 'Entity: '+ entity
					screen.add_screen(diapo, entity, diapo)
	screen.close()
	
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