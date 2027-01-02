# spiele.py : wohin gingen die Spiele? Uebernommene Spiele bei Abzweigungen zaehlen nur einmal. Zahlen in Mio.
import struct,subprocess,sys
def f(p):return struct.unpack('q',open(p,'rb').read(17)[9:])[0]/1e6
def z(n):
    subprocess.run(['git','fetch','-q','origin','sicherung-'+n]);b=subprocess.run(['git','show',f'FETCH_HEAD:laeufe/{n}/stand.bin'],capture_output=True).stdout
    return struct.unpack('q',b[9:17])[0]/1e6
L=lambda n:f(f'laeufe/{n}/stand.bin')
AN=[n for n in ('an1','an2') if subprocess.run(['git','ls-remote','--exit-code','origin','sicherung-'+n],capture_output=True).returncode==0]
T=[('Vorversuche: welche Art zu lernen taugt?',5,sum(map(L,'dmc2k dmc8k dmc90k ppo50 ppo90'.split()))),
('Die ersten vier Schüler, jeder für sich',4,sum(map(L,'s1 s2 s3 s4'.split()))),
('Acht weitere Schüler, jeder für sich',8,sum(f(f'laeufe/fertig/u{i}.bin') for i in range(1,9))),
('Der beste Schüler, geübt auf fünf Rechnern',1,sum(z(f'g{i}')-17.94048 for i in range(1,5))+(58.212352-17.94048)+(L('g5')-64.714752)),
('Ein Schüler mit mehr Gedächtnis, geübt auf vier Rechnern',1,(z('h1')-35.332096)+(z('h2')-35.332096)+(z('h3')-36.642816)+(65.1264-36.642816)),
('Drei kurze Versuche mit anderen Lernwegen',3,L('a1')+L('a2')+L('a3')-3*64.00409),
('Angreifer, die nur die KI schlagen wollen',len(AN),sum(z(n)-80.848896 for n in AN))]
for a in T:print(f'{a[0]};{a[1]};{a[2]:.1f}')
print(f'Summe;{sum(a[1] for a in T)};{sum(round(a[2],1) for a in T):.1f}')
