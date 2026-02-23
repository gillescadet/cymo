#Gilles Cadet (November 2010)

import cymo_common
import sys, os, time, fnmatch, commands, shutil, subprocess, math, datetime

global_categories = ['ENT_LIP_SUP_15', 'ENT_CC', \
	'PLAT_LIP_SUP_15', 'PLAT_PL_INF_1', 'PLAT_POIS_100', 'PLAT_BAC', 'PLAT_VPO_INF_70', \
	'ACC_LC_SUP_50', 'ACC_FEC', \
	'DES_CAL_SUP_150', 'DES_CAL_100_A_150', 'DES_CAL_SUP_100_LIP_INF_5', 'DES_LIP_SUP_15_GLU_INF_20', 'DES_LIP_INF_15_GLU_INF_20', 'DES_FTS']
global_categories_number = [4, 12, 4, 2, 4, 4, 4, 10, 10, 8, 4, 6, 3, 4, 8]
global_categories_check = [-1, 1, -1, -1, 1, 1, -1, 0, 0, 1, 1, 1, -1, -1, 1]
global_latex_keys = ['EntA', 'EntB', 'ProA', 'ProB', 'ProC', 'ProD', 'ProE', 'AccA', 'AccB', 'FroA', 'FroB', 'DesA', 'DesB', 'DesC', 'DesD']
global_latex_shorts = ['Ent~L>15', 'CruCui', 'Pro~L>15', 'Pro~P/L<1', 'Poisson', 'BAC', 'VPO>70', 'LC>50', 'Fec', 'Ca>150', '100<Ca<150', 'Ca>100\&L<5', 'L>15\&G<20', 'L<15\&G<20', 'Fruit']

def date_to_str(date):
	return date.strftime('%d/%m/%Y')

def short_date_to_str(date):
	return date.strftime('%d/%m')
	
def add_week_latex(f, table, week, first_day, day_count, recettes_check):
	week_day = first_day.weekday()
	for i in xrange(0, 5):
		jmax = len(table[i])
		for j in xrange(0, jmax):
			check_line = ''
			recette = table[i][j]
			if recettes_check.has_key(recette):
				categories = recettes_check[recette]
				for index, c in enumerate(global_categories):
					if c.lower() in categories:
						#check_line += global_latex_keys[index] + '~' 
						if len(check_line):
							check_line += '~+~'
						check_line += global_latex_shorts[index].replace('_', '\_')
			table[i][j] = table[i][j].replace(';', '\\newline\\newline')
			if len(check_line):
				table[i][j] += '\\formatrecetteinfo{%s}' % check_line 
		for j in xrange(jmax, 5):
			if i < week_day or i >= week_day + day_count:
				table[i].append('-')
			else:
				table[i].append('')
				
	week_first_day = first_day
	one_day = datetime.timedelta(days=1)
	while week_first_day.weekday() > 0:
		week_first_day -= one_day
			
	f.write('\\mytabbegin{%02d}{%s}{%s}\n' % (week, date_to_str(week_first_day), date_to_str(week_first_day + datetime.timedelta(days=4))))
	composantes = ['A', 'B', 'C', 'D', 'E']
	for j in xrange(0, 5):
		f.write('\\mytabaddc%c{%s}{%s}{%s}{%s}\n' % (composantes[j], table[0][j], table[1][j], table[3][j], table[4][j]));
	f.write('\\end{tabularx}\n');
	f.write('\\newpage\n');
	f.write('\n');
	
def check_recettes(file, recettes, recettes_check):
	f = open(file, 'w')
	keys = recettes.keys()
	keys.sort()
	no_recette_count = 0
	for r in keys:
			if not recettes_check.has_key(r):
				f.write('%s\n' % r)
				no_recette_count += 1
	f.close()
	return no_recette_count
					
def make_recettes(file, recettes):
	f = open(file, 'w')
	keys = recettes.keys()
	keys.sort()
	for k in keys:
		if len(k):
			f.write('"%s", %d\n' % (k, recettes[k]))
	f.close()

def make_latex(file, records, headers, recettes_check):
	f = open(file, 'w')
	f.write('%Gilles Cadet (November 2010)\n')
	f.write('\n');
	f.write('\\input{menu_header}\n')
	f.write('\n');
	f.write('\\mydocbegin\n')	
	f.write('\n');
	
	last_week = ''
	day_count = 0
	for r in records:
		d = r['date']
		d_iso = d.isocalendar()
		d_year = d_iso[0]
		d_week = d_iso[1]
		d_day = d.weekday()
		if d_day in [0, 1, 3, 4]:
			cur_week = '%04d%02d' % (d_year, d_week)
			if cur_week != last_week:
				if day_count:
					add_week_latex(f, table, last_d_week, first_day, day_count, recettes_check)
				table = [[], [], [], [], []]
				first_day = d
				day_count = 0
				last_week = cur_week	
				last_d_week = d_week		
			for i, h in enumerate(headers):
				if h != 'date': 
					table[d_day].append(r[h])
			day_count += 1
			
	if day_count:
		add_week_latex(f, table, last_d_week, first_day, day_count, recettes_check)
		
	f.write('\\end{document}\n')	
			
	f.close()
	
def get_cat_index(cat):
	cat = cat.upper()
	for i, c in enumerate(global_categories):
		if c == cat:
			return i
	return -1

def get_code_index(code):
	for i, c in enumerate(global_latex_keys):
		if c == code:
			return i
	return -1
	
def add_constat_title(code, tab_titles, f):
	f.write('\\formatcattit{\defcattit%s}{%s}\n' % (code, tab_titles))
	
def add_constat_line(code, tab_cat, f):
	code_index = get_code_index(code)
	f.write('\\formatcatline{\defcat%s}{\defali%s}{\deffq%s}{%s}\n' % (code, code, code, tab_cat[global_categories[code_index]]))

def format_constat_value(c, v):
	valid = 0
	i = get_cat_index(c)
	if i >= 0:
		check = global_categories_check[i]	
		if check < 0:
			valid = v <= global_categories_number[i]
		elif check > 0:
			valid = v >= global_categories_number[i]
		else:
			valid = v == global_categories_number[i]
	if valid: 	
		return '\\formatcatvalidvalue{%d}' % v
	elif i >= 0 and abs(v - global_categories_number[i]) == 1:
		return '\\formatcatwarningvalue{%d}' % v
	return '\\formatcatnotvalidvalue{%d}' % v

def make_constat(file, periods):
	f = open(file, 'w')
	f.write('%Gilles Cadet (November 2010)\n')
	f.write('\n');
	f.write('\\input{gemrcn_header}\n')
	f.write('\n');
	f.write('\\mydocbegin\n')	
	f.write('\n');
	
	for p in periods:
		f.write('\\formatperiodtitle{%s}{%s}{%d}\n' % (date_to_str(p[0]), date_to_str(p[1]), p[2]))
		if p[2] >= 20:				
			sub_periods = p[3]			
			tab_format = '|X|c|'
			tab_periods = ''
			tab_titles = ''
			tab_cat = {}
			for c in global_categories:
				tab_cat[c] = ''
			for sp in sub_periods: 
				tab_format += 'c|'
				tab_periods += '& \\formatcatperiod{Du %s au %s}' % (short_date_to_str(sp[0]), short_date_to_str(sp[1]))
				tab_titles += '&'
				for c, v in sp[2].items():
					tab_cat[c.upper()] += '& %s' % format_constat_value(c, v)
			for c, s in tab_cat.items():
				tokens = s.split('&')
				for i in xrange(len(tokens)-1, len(sub_periods)):
					tab_cat[c] += '& %s' % format_constat_value(c, 0) 				
			f.write('\\begin{tabularx}{\\textwidth}{%s}\n' % tab_format)
			f.write('\\hline\n')
			f.write('\\formatcatheader{\\defcathA}{\\defcathB}{\\defcathC}{%s}\n' % tab_periods)
			#Entree
			add_constat_title('Ent', tab_titles, f)
			add_constat_line('EntA', tab_cat, f)
			add_constat_line('EntB', tab_cat, f)
			#Plat protitique
			add_constat_title('Pro', tab_titles, f)
			add_constat_line('ProA', tab_cat, f)
			add_constat_line('ProB', tab_cat, f)
			add_constat_line('ProC', tab_cat, f)
			add_constat_line('ProD', tab_cat, f)
			add_constat_line('ProE', tab_cat, f)
			#Accompagnement
			add_constat_title('Acc', tab_titles, f)
			add_constat_line('AccA', tab_cat, f)
			add_constat_line('AccB', tab_cat, f)
			#Fromage
			add_constat_title('Fro', tab_titles, f)
			add_constat_line('FroA', tab_cat, f)
			add_constat_line('FroB', tab_cat, f)
			#Dessert
			add_constat_title('Des', tab_titles, f)
			add_constat_line('DesA', tab_cat, f)
			add_constat_line('DesB', tab_cat, f)
			add_constat_line('DesC', tab_cat, f)
			add_constat_line('DesD', tab_cat, f)
			f.write('\\hline\n')
			f.write('\\end{tabularx}\n')			
		else:
			f.write('\n')
			f.write('P\xe9riode trop courte pour \xe9tablir un constat\n')
		f.write('\n')
		f.write('\\newpage\n')
		f.write('\n')
	
	f.write('\\mydocend\n')	
			
	f.close()

def check_gemrcn(records, recettes_check):
	last_week = 0
	day_count = 0
	periods = []
	for r in records:
		d = r['date']
		d_iso = d.isocalendar()
		d_year = d_iso[0]
		d_week = d_iso[1]
		d_day = d.weekday()
		if d_day in [0, 1, 3, 4]:
			cur_week = d_year * 100 + d_week
			if cur_week - last_week > 1: #new period				
				if day_count:
					periods.append([first_day, last_day, day_count, cur_week]) 
				first_day = d
				day_count = 0
			last_week = cur_week					
			last_day = d			
			day_count += 1
	if day_count:
		periods.append([first_day, last_day, day_count, None])
	if not len(periods):
		print 'No periods'
		return
	print "Periods:"
	for p in periods:
		print "%d days" % p[2], p[0], p[1], p[1]-p[0]
		if p[2] >= 20:
			day_count = 0
			sub_periods = []
			sp_day_count = 0
			sp_first_record = -1
			categories_count = {}
			for i, r in enumerate(records):
				d = r['date']				
				if d >= p[0]:
					if sp_first_record < 0:
						sp_first_record = i					
					#add this record				
					for header, recette in r.items():
						if header != 'date':
							if len(recette):
								if not recettes_check.has_key(recette):
									print 'Unknown recette: %s' % recette
								else:
									categories = recettes_check[recette]
									for c in categories:
										if categories_count.has_key(c):
											categories_count[c] += 1
										else:
											categories_count[c] = 1
					sp_day_count += 1
					day_count += 1					
					if sp_day_count == 20:						
						r1 = records[sp_first_record]
						sub_periods.append([r1['date'], d, categories_count.copy()])
						#remove first record
						for header, recette in r1.items():
							if header != 'date':
								if recettes_check.has_key(recette):
									categories = recettes_check[recette]
									for c in categories:
										categories_count[c] -= 1
						sp_day_count -= 1 
						sp_first_record += 1
					if day_count == p[2]:
						break
			for sp in sub_periods:
				print "Sub period", sp[0], sp[1]
				for c, v in sp[2].items():
					i = get_cat_index(c)
					if i >= 0:
						check = global_categories_check[i]
						valid = "NO"						
						if check < 0:
							if v <= global_categories_number[i]: 
								valid = 'OK'
							print " - %s %02d <= %02d %s" % (valid, v, global_categories_number[i], c)
						elif check > 0:
							if v >= global_categories_number[i]:
								valid = 'OK'
							print " - %s %02d >= %02d %s" % (valid, v, global_categories_number[i], c)
						else:
							if v == global_categories_number[i]:
								valid = 'OK'
							print " - %s %02d = %02d %s" % (valid, v, global_categories_number[i], c)
					else: 
						print " - %02d %s" % (v, c)
			p[3] = sub_periods
	return periods

def parse_menu(file):
	f = open(file, 'r')
	first_line = 1
	headers = []
	records = []
	recettes = {}
	line_count = 0
	delete_chars = '"\n\r\t'
	for line in f:
		if first_line: #read headersl
			has_date = 0
			cells = line.split(',')			
			for c in cells:
				h = c.lower().translate(None, delete_chars)
				if h == 'date':
					has_date = 1
				headers.append(h)
				print h
			print "%d headers :" % len(headers)
			first_line = 0
			if not has_date:
				print 'No date field'
				return
		else: #read lines
			cells = line.split(',')
			record = {}
			not_empty_cell_count = 0
			for i, c in enumerate(cells):
				c = c.translate(None, delete_chars)
				record[headers[i]] = c
				if headers[i] != 'date' and len(c):
					if recettes.has_key(c):
						recettes[c] += 1
					else:
						recettes[c] = 1
				if len(c):			
					not_empty_cell_count += 1
			if not_empty_cell_count > 1:
				date_parts = record['date'].split('/')			
				day = int(date_parts[0]) 
				month = int(date_parts[1])
				year = int(date_parts[2])
				date = datetime.date(year, month, day)
				record['date'] = date			
				records.append(record)
				line_count += 1
				#if line_count < 10:
					#print 'Line %d' % line_count, record
			#else:
				#print 'Line %d' % line_count, record
	f.close()	
	print '%d lines' % line_count
	return [records, headers, recettes]

def parse_recette(file):
	f = open(file, 'r')
	first_line = 1
	headers = []
	records = {}
	line_count = 0
	delete_chars = '"\n\r\t'
	for line in f:
		if first_line: #read headers
			cells = line.split(',')			
			for c in cells:
				h = c.lower().translate(None, delete_chars)
				headers.append(h)
				print h
			print "%d headers :" % len(headers)
			first_line = 0
		else: #read lines
			cells = line.split(',')
			recette = ''
			categories = []			 
			for i, c in enumerate(cells):
				c = c.translate(None, delete_chars)
				if i == 0:
					recette = c
				elif len(c):
					categories.append(headers[i])
			if len(recette) and not records.has_key(recette):
				records[recette] = categories									
				line_count += 1
	f.close()	
	print '%d lines' % line_count
	return records
	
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
	menu_files = cymo_common.select_files(csv_files, 0, "Choose a menu file :")
	if len(menu_files):
		recette_files = cymo_common.select_files(csv_files, 0, "Choose a recettes file :")
		if len(recette_files):
			#menu file
			f = menu_files[0]
			parse_results = parse_menu(f)		
			if len(parse_results):
				file_ext = os.path.splitext(f)			
				records = parse_results[0]
				headers = parse_results[1]
				recettes = parse_results[2]
				#recettes
				file_recettes = file_ext[0]  + '.recettes.csv'
				sorted(records, key=lambda r: r['date'])			
				make_recettes(file_recettes, recettes)
				#recettes file
				f = recette_files[0]
				recettes_check = parse_recette(f)
				#latex
				file_latex = file_ext[0]  + '.tex'
				make_latex(file_latex, records, headers, recettes_check)						
				#check
				file_recettes_check = file_ext[0]  + '.recettes_check.csv'
				no_recette_count = check_recettes(file_recettes_check, recettes, recettes_check)
				if no_recette_count:
					print '%d recettes not found' % no_recette_count
					return			  	
				#gemrcn
				periods = check_gemrcn(records, recettes_check)
				#latex
				constat_latex = file_ext[0]  + '_constat.tex'
				make_constat(constat_latex, periods)
	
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