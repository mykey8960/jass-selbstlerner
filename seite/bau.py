# Setzt die Inhalte in die Vorlage ein -> seite/index.html
import json
t=open('seite/vorlage.html').read(); d={}
exec(open('seite/inhalt.py').read(),d)
for k in ['KOPF','STAND','ZAHLEN','KURVENTEXT','ERKENNTNISSE','FEHL','NAECHST','FRAGEN']:
    assert f'<!--{k}-->' in t; t=t.replace(f'<!--{k}-->',d[k])
t=t.replace('/*PUNKTE*/[]',json.dumps(d['PUNKTE'])); assert 'ß' not in t
open('seite/index.html','w').write(t)
