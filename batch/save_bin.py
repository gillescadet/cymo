#Gilles Cadet (March 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math, re, datetime
from datetime import datetime, date, time
						
def script():
	#user input
	today = datetime.now()
	#bin_dir = './' + today.strftime('BIN_%d%m%y_%H%M%S')
	bin_dir = '../bin'
	print "Bin dir: " + bin_dir
	if (raw_input("Continue (y/n): ") == 'y'):
		cymo_common.ensure_dir(bin_dir);
		files = cymo_common.get_all_files('.');
		for f in files:
			if f.endswith(".exe") or f.endswith(".dll") or f.endswith(".ini"):
				print 'Copy ' + f + ' to ' + bin_dir;
				shutil.copy(f, bin_dir + '/' + f)
	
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