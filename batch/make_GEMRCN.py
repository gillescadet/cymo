#Gilles Cadet (November 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math, datetime

valid_headers = ['cat\xe9gories', 'constat', 'validit\xe9', 'commentaire']
categories = ['ENT_LIP_SUP_15', 'ENT_CC', \
	'PLAT_LIP_SUP_15', 'PLAT_PL_INF_1', 'PLAT_POIS_100', 'PLAT_BAC', 'PLAT_VPO_INF_70', \
	'ACC_LC_SUP_50', 'ACC_FEC', \
	'DES_CAL_SUP_150', 'DES_CAL_100_A_150', 'DES_CAL_SUP_100_LIP_INF_5', 'DES_LIP_SUP_15_GLU_INF_20', 'DES_LIP_INF_15_GLU_INF_20', 'DES_FTS']
latex_keys = ['EA', 'EB', 'PA', 'PB', 'PC', 'PD', 'PE', 'AA', 'AB', 'DA', 'DB', 'DC', 'DD', 'DE', 'DF']
	
def make_latex(file, records, headers):
	f = open(file, 'w')
	f.write('%Gilles Cadet (November 2010)\n')
	f.write('\n')
	f.write('\\input{GEMRCN_header}\n')
	f.write('\n')
	f.write('\\begin{document}\n')
	f.write('\n')
	f.write('\\mytabbegin\n')
	f.write('\n')
	
	for i, cat in enumerate(categories):
		if records.has_key(cat):
			r = records[cat]
			f.write('\\mytabaddc%s{%s}{%s}{%s}\n' % (latex_keys[i], r[valid_headers[1]], r[valid_headers[2]], r[valid_headers[3]]))
		else:
			f.write('\\mytabaddc%s{-}{-}{-}\n' % latex_keys[i])
			
	f.write('\n')
	f.write('\\mytabend\n')
	f.write('\n')
	f.write('\\end{document}\n')
	
	f.close()

def parse_file(file):
	f = open(file, 'r')
	first_line = 1
	headers = []
	records = {}
	line_count = 0
	delete_chars = '"\n\r\t'	
	has_headers = [0, 0, 0, 0]	

	for line in f:
		if first_line: #read headers
			has_cat = 0
			has_validite = 0
			has_comment = 0
			cells = line.split(',')			
			for c in cells:
				h = c.lower().translate(None, delete_chars)
				if h in valid_headers:
					for i, vh in enumerate(valid_headers):
						if h == vh:
							has_headers[i] = 1
							break
				headers.append(h)
				print h
			print "%d headers :" % len(headers)
			first_line = 0
			if not has_headers[0] or not has_headers[1]:
				print 'No cat or validite fields'
				return
		else: #read lines
			cells = line.split(',')
			record = {}
			not_empty_cell_count = 0
			for i, c in enumerate(cells):
				c = c.translate(None, delete_chars)
				record[headers[i]] = c
				if len(c):			
					not_empty_cell_count += 1
			cat = record[valid_headers[0]]
			if not_empty_cell_count > 1 and cat in categories and not cat in records:
				records[cat] = record
				line_count += 1
			else:
				print 'Not valid cat %s' % cat
	f.close()	
	print '%d lines' % line_count
	return [records, headers]

def script():
	#user input
	files = cymo_common.get_all_files('.')
	csv_files = []
	for f in files:
		file_ext = os.path.splitext(f)
		file = file_ext[0] 
		ext = file_ext[1]
		if (ext == '.csv'):
			csv_files.append(f)
	files = cymo_common.select_files(csv_files, 0)
	if len(files):
		f = files[0]
		parse_results = parse_file(f)		
		if len(parse_results):
			file_ext = os.path.splitext(f)			
			records = parse_results[0]
			headers = parse_results[1]
			#latex
			file_latex = file_ext[0]  + '.tex'
			make_latex(file_latex, records, headers)			
	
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