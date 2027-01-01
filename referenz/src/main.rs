//! Unabhängige Referenz-Umsetzung zum Gegenprüfen (Format: siehe REGELN.txt).

mod regeln;
mod spiel;
#[cfg(test)]
mod tests;

use std::io::{self, BufRead, BufWriter, Write};

fn main() {
    if let Err(e) = lauf() {
        eprintln!("referenz: {e}");
        std::process::exit(1);
    }
}

fn lauf() -> Result<(), String> {
    let mut aus = BufWriter::with_capacity(1 << 20, io::stdout().lock());
    let mut text = String::new();
    for (i, zeile) in io::stdin().lock().lines().enumerate() {
        let zeile = zeile.map_err(|e| e.to_string())?;
        if zeile.trim().is_empty() {
            continue;
        }
        let eingabe = spiel::lies(&zeile).map_err(|e| format!("Zeile {}: {e}", i + 1))?;
        text.clear();
        spiel::schreibe(&spiel::spiele(&eingabe), &mut text);
        aus.write_all(text.as_bytes()).map_err(|e| e.to_string())?;
    }
    aus.flush().map_err(|e| e.to_string())
}
