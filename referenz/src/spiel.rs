//! Ablauf eines Spiels sowie Lesen und Schreiben des Austauschformats.

use crate::regeln::*;
use std::fmt::Write;

pub struct Eingabe {
    pub haende: [Maske; 4],
    pub vorhand: usize,
    pub r1: u64,
    pub r2: u64,
    pub zufall: [u64; 36],
}

pub struct Zug {
    pub sitz: usize,
    pub erlaubt: Maske,
    pub karte: Karte,
    /// Punkte der beiden Parteien nach diesem Zug.
    pub punkte: [u32; 2],
}

pub struct Verlauf {
    pub art: Spielart,
    pub zuege: Vec<Zug>,
}

pub fn lies(zeile: &str) -> Result<Eingabe, String> {
    let mut zahlen = [0u64; 75];
    let mut anzahl = 0;
    for wort in zeile.split_whitespace() {
        let ziel = zahlen.get_mut(anzahl).ok_or("mehr als 75 Zahlen")?;
        *ziel = wort.parse().map_err(|_| format!("keine gültige Zahl: {wort}"))?;
        anzahl += 1;
    }
    if anzahl != 75 {
        return Err(format!("75 Zahlen erwartet, {anzahl} erhalten"));
    }
    let sitz = |z: u64| if z < 4 { Ok(z as usize) } else { Err(format!("ungültiger Sitz {z}")) };

    let mut haende = [0; 4];
    for k in 0..36 {
        haende[sitz(zahlen[k])?] |= bit(k);
    }
    if haende.iter().any(|h: &Maske| h.count_ones() != 9) {
        return Err("nicht jeder Sitz hat 9 Karten".into());
    }
    let mut zufall = [0; 36];
    zufall.copy_from_slice(&zahlen[39..]);
    Ok(Eingabe { haende, vorhand: sitz(zahlen[36])?, r1: zahlen[37], r2: zahlen[38], zufall })
}

/// Die n-te Karte der Menge, aufsteigend nach Kartennummer.
fn nte_karte(menge: Maske, n: usize) -> Karte {
    (0..36).filter(|&k| menge & bit(k) != 0).nth(n).expect("n < Anzahl Karten")
}

pub fn spiele(e: &Eingabe) -> Verlauf {
    let art = ansage(e.r1, e.r2);
    let mut haende = e.haende;
    let mut punktestand = [0u32; 2];
    let mut zuege = Vec::with_capacity(36);
    let mut ausspieler = e.vorhand;

    for stichnr in 0..9 {
        let mut stich = [0; 4];
        for i in 0..4 {
            let sitz = (ausspieler + i) % 4;
            let moeglich = erlaubt(art, haende[sitz], &stich[..i]);
            let z = e.zufall[stichnr * 4 + i];
            let karte = nte_karte(moeglich, (z % moeglich.count_ones() as u64) as usize);
            haende[sitz] &= !bit(karte);
            stich[i] = karte;

            if i == 3 {
                // Stich fertig: gutschreiben, Gewinner spielt als Nächster aus.
                ausspieler = (ausspieler + gewinner(art, &stich)) % 4;
                let letzter = if stichnr == 8 { 5 } else { 0 };
                punktestand[ausspieler % 2] +=
                    stich.iter().map(|&k| punkte(art, k)).sum::<u32>() + letzter;
            }
            zuege.push(Zug { sitz, erlaubt: moeglich, karte, punkte: punktestand });
        }
    }
    Verlauf { art, zuege }
}

pub fn schreibe(v: &Verlauf, aus: &mut String) {
    write!(aus, "{}", v.art.nummer()).unwrap();
    for z in &v.zuege {
        write!(aus, " {}:{:x}:{}:{}:{}", z.sitz, z.erlaubt, z.karte, z.punkte[0], z.punkte[1]).unwrap();
    }
    aus.push('\n');
}
