# Setzt die Inhalte in die Vorlage ein -> seite/index.html und index.html (GitHub-Webseite)
import json
t=open('seite/vorlage.html').read(); d={}
exec(open('seite/inhalt.py').read(),d)
for k in ['KOPF','STAND','ZAHLEN','PUNKTE','REGELN','BESSER1','BESSER2','BESSER3','ZIEL','NAECHST','SPIELE']:
    assert f'<!--{k}-->' in t,k; t=t.replace(f'<!--{k}-->',d[k])
for k in ['K1','O1','K2','O2']: t=t.replace(f'/*{k}*/',json.dumps(d[k],ensure_ascii=False))
t=t.replace('−','−'); assert 'ß' not in t
open('seite/index.html','w').write(t); open('index.html','w').write(t)
