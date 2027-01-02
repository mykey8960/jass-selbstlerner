# Setzt die Inhalte in die Vorlage ein -> seite/index.html und index.html (GitHub-Webseite)
import json
t=open('seite/vorlage.html').read(); d={}
exec(open('seite/inhalt.py').read(),d)
for k in ['KOPF','STAND','ZAHLEN','REGELN','WEITER','KURVENTEXT','ERKENNTNISSE','FEHL','NAECHST','FRAGEN']:
    assert f'<!--{k}-->' in t; t=t.replace(f'<!--{k}-->',d[k])
t=t.replace('/*PUNKTE*/[]',json.dumps(d['PUNKTE'])); assert 'ß' not in t
open('seite/index.html','w').write(t)
open('index.html','w').write(t if 'name="viewport"' in t else t.replace('<meta charset="utf-8">','<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">',1)) # Max will die Zahlen auch auf der GitHub-Webseite
