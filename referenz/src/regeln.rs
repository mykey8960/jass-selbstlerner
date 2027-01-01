//! Spielregeln, direkt nach REGELN.txt.
//! Karte = Farbe*9 + Rang; eine Kartenmenge ist eine 36-Bit-Maske.

pub type Karte = usize;
pub type Maske = u64;

// Ränge, soweit sie in den Regeln namentlich vorkommen.
pub const SECHS: usize = 0;
pub const ACHT: usize = 2;
pub const NELL: usize = 3;
pub const ZEHN: usize = 4;
pub const BAUER: usize = 5;
pub const DAME: usize = 6;
pub const KOENIG: usize = 7;
pub const ASS: usize = 8;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Spielart {
    Trumpf(usize),
    Obenabe,
    Undenufe,
}

impl Spielart {
    pub fn aus_nummer(n: u64) -> Spielart {
        match n {
            0..=3 => Spielart::Trumpf(n as usize),
            4 => Spielart::Obenabe,
            5 => Spielart::Undenufe,
            _ => panic!("unbekannte Spielart {n}"),
        }
    }

    pub fn nummer(self) -> usize {
        match self {
            Spielart::Trumpf(f) => f,
            Spielart::Obenabe => 4,
            Spielart::Undenufe => 5,
        }
    }

    pub fn ist_trumpf(self, k: Karte) -> bool {
        self == Spielart::Trumpf(farbe(k))
    }
}

/// Vorhand wählt r1 % 7; bei 6 (schieben) wählt der Partner r2 % 6.
pub fn ansage(r1: u64, r2: u64) -> Spielart {
    match r1 % 7 {
        6 => Spielart::aus_nummer(r2 % 6),
        n => Spielart::aus_nummer(n),
    }
}

pub fn farbe(k: Karte) -> usize {
    k / 9
}

pub fn rang(k: Karte) -> usize {
    k % 9
}

pub fn bit(k: Karte) -> Maske {
    1 << k
}

fn farbmaske(f: usize) -> Maske {
    0x1ff << (9 * f)
}

/// Stärke einer Karte innerhalb ihrer Farbe (grösser = höher).
pub fn staerke(art: Spielart, k: Karte) -> usize {
    let r = rang(k);
    match art {
        Spielart::Undenufe => ASS - r,
        _ if art.ist_trumpf(k) => match r {
            BAUER => 8,
            NELL => 7,
            ASS => 6,
            KOENIG => 5,
            DAME => 4,
            ZEHN => 3,
            _ => r, // 8, 7, 6
        },
        _ => r,
    }
}

pub fn punkte(art: Spielart, k: Karte) -> u32 {
    let r = rang(k);
    let ohne_trumpf = matches!(art, Spielart::Obenabe | Spielart::Undenufe);
    match r {
        BAUER if art.ist_trumpf(k) => 20,
        NELL if art.ist_trumpf(k) => 14,
        ACHT if ohne_trumpf => 8,
        SECHS if art == Spielart::Undenufe => 11,
        ASS if art == Spielart::Undenufe => 0,
        ASS => 11,
        ZEHN => 10,
        KOENIG => 4,
        DAME => 3,
        BAUER => 2,
        _ => 0,
    }
}

/// Sticht `neu` die bisher beste Karte `beste`?
/// `beste` ist immer ein Trumpf oder eine Karte der ausgespielten Farbe.
pub fn schlaegt(art: Spielart, neu: Karte, beste: Karte) -> bool {
    if farbe(neu) == farbe(beste) {
        staerke(art, neu) > staerke(art, beste)
    } else {
        art.ist_trumpf(neu)
    }
}

/// Position (0..) der Karte, die im Stich `stich` vorne liegt.
pub fn gewinner(art: Spielart, stich: &[Karte]) -> usize {
    let mut beste = 0;
    for i in 1..stich.len() {
        if schlaegt(art, stich[i], stich[beste]) {
            beste = i;
        }
    }
    beste
}

/// Welche Karten aus `hand` dürfen zum (evtl. leeren) Stich gelegt werden?
pub fn erlaubt(art: Spielart, hand: Maske, stich: &[Karte]) -> Maske {
    let Some(&erste) = stich.first() else {
        return hand; // Ausspielen: frei
    };
    let verlangte = hand & farbmaske(farbe(erste));

    let Spielart::Trumpf(t) = art else {
        // Obenabe / Undenufe: angeben, sonst frei.
        return if verlangte != 0 { verlangte } else { hand };
    };
    let truempfe = hand & farbmaske(t);

    if farbe(erste) == t {
        // Trumpf ausgespielt: angeben, ausser ohne Trumpf oder mit blankem Bauer.
        let blanker_bauer = truempfe == bit(t * 9 + BAUER);
        return if truempfe == 0 || blanker_bauer { hand } else { truempfe };
    }

    // Andere Farbe ausgespielt: angeben oder stechen; ohne die Farbe frei.
    let grundsaetzlich = if verlangte != 0 { verlangte | truempfe } else { hand };

    // Untertrumpfen verboten, ausser es bleibt sonst nichts.
    let vorne = stich[gewinner(art, stich)];
    if !art.ist_trumpf(vorne) {
        return grundsaetzlich;
    }
    let tiefere = (t * 9..t * 9 + 9)
        .filter(|&k| truempfe & bit(k) != 0 && !schlaegt(art, k, vorne))
        .fold(0, |m, k| m | bit(k));
    let ohne_untertrumpfen = grundsaetzlich & !tiefere;
    if ohne_untertrumpfen != 0 {
        ohne_untertrumpfen
    } else {
        grundsaetzlich
    }
}
