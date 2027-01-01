use crate::regeln::*;
use crate::spiel::*;

const SCHAUFEL: usize = 0;
const HERZ: usize = 1;
const KREUZ: usize = 2;
const SIEBEN: usize = 1;

fn k(f: usize, r: usize) -> Karte {
    f * 9 + r
}
fn m(karten: &[Karte]) -> Maske {
    karten.iter().fold(0, |a, &c| a | bit(c))
}
const HERZ_TRUMPF: Spielart = Spielart::Trumpf(HERZ);

#[test]
fn stechen_immer_erlaubt_aber_nicht_abwerfen() {
    let hand = m(&[k(SCHAUFEL, ASS), k(HERZ, SECHS), k(KREUZ, ZEHN)]);
    let stich = [k(SCHAUFEL, SIEBEN)];
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &stich), m(&[k(SCHAUFEL, ASS), k(HERZ, SECHS)]));
    // Ohne die Farbe frei; ohne Trumpfspiel nur angeben.
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &[k(3, SIEBEN)]), hand);
    assert_eq!(erlaubt(Spielart::Obenabe, hand, &stich), m(&[k(SCHAUFEL, ASS)]));
    assert_eq!(erlaubt(Spielart::Obenabe, hand, &[k(3, SIEBEN)]), hand);
}

#[test]
fn untertrumpfen_verboten() {
    let stich = [k(SCHAUFEL, SIEBEN), k(HERZ, ASS)];
    // Mit Farbe: Farbe oder höherer Trumpf (Nell schlägt Ass, König nicht).
    let hand = m(&[k(SCHAUFEL, ZEHN), k(HERZ, KOENIG), k(HERZ, NELL), k(KREUZ, SECHS)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &stich), m(&[k(SCHAUFEL, ZEHN), k(HERZ, NELL)]));
    // Ohne Farbe: alles ausser dem tieferen Trumpf.
    let hand = m(&[k(HERZ, KOENIG), k(HERZ, NELL), k(KREUZ, SECHS)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &stich), m(&[k(HERZ, NELL), k(KREUZ, SECHS)]));
    // Nur Trümpfe, einer höher: der höhere muss gelegt werden.
    let hand = m(&[k(HERZ, KOENIG), k(HERZ, NELL)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &stich), m(&[k(HERZ, NELL)]));
}

#[test]
fn untertrumpfen_ausnahme_nur_tiefere_truempfe() {
    let hand = m(&[k(HERZ, KOENIG), k(HERZ, SECHS)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &[k(SCHAUFEL, SIEBEN), k(HERZ, ASS)]), hand);
}

#[test]
fn untertrumpfen_misst_sich_am_hoechsten_trumpf() {
    let stich = [k(SCHAUFEL, SIEBEN), k(HERZ, SECHS), k(HERZ, BAUER)];
    let hand = m(&[k(HERZ, NELL), k(KREUZ, SECHS)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, hand, &stich), m(&[k(KREUZ, SECHS)]));
}

#[test]
fn trumpf_ausgespielt() {
    let stich = [k(HERZ, ASS)];
    let mit = |r: &[usize]| r.iter().fold(m(&[k(KREUZ, SECHS)]), |a, &r| a | bit(k(HERZ, r)));
    // Blanker Bauer: frei, der Bauer bleibt spielbar.
    assert_eq!(erlaubt(HERZ_TRUMPF, mit(&[BAUER]), &stich), mit(&[BAUER]));
    // Nicht blank: Trumpf angeben; tiefere Trümpfe sind hier erlaubt.
    let truempfe = m(&[k(HERZ, BAUER), k(HERZ, SECHS)]);
    assert_eq!(erlaubt(HERZ_TRUMPF, mit(&[BAUER, SECHS]), &stich), truempfe);
    // Blankes Nell muss angegeben werden; ganz ohne Trumpf frei.
    assert_eq!(erlaubt(HERZ_TRUMPF, mit(&[NELL]), &stich), m(&[k(HERZ, NELL)]));
    assert_eq!(erlaubt(HERZ_TRUMPF, mit(&[]), &stich), mit(&[]));
    // Blanker Bauer befreit nicht, wenn eine andere Farbe ausgespielt ist.
    let hand = m(&[k(SCHAUFEL, ASS), k(HERZ, BAUER), k(KREUZ, SECHS)]);
    assert_eq!(
        erlaubt(HERZ_TRUMPF, hand, &[k(SCHAUFEL, SECHS)]),
        m(&[k(SCHAUFEL, ASS), k(HERZ, BAUER)])
    );
}

fn reihenfolge(art: Spielart, f: usize) -> Vec<usize> {
    let mut r: Vec<usize> = (0..9).collect();
    r.sort_by_key(|&r| std::cmp::Reverse(staerke(art, k(f, r))));
    r
}

#[test]
fn rangfolgen() {
    assert_eq!(reihenfolge(Spielart::Undenufe, HERZ), [0, 1, 2, 3, 4, 5, 6, 7, 8]);
    assert_eq!(reihenfolge(Spielart::Obenabe, HERZ), [8, 7, 6, 5, 4, 3, 2, 1, 0]);
    assert_eq!(reihenfolge(HERZ_TRUMPF, KREUZ), [8, 7, 6, 5, 4, 3, 2, 1, 0]);
    assert_eq!(
        reihenfolge(HERZ_TRUMPF, HERZ),
        [BAUER, NELL, ASS, KOENIG, DAME, ZEHN, ACHT, SIEBEN, SECHS]
    );
}

#[test]
fn stichgewinn() {
    // Undenufe: 6 schlägt Ass, fremde 6 zählt nicht.
    let stich = [k(HERZ, ASS), k(HERZ, SIEBEN), k(KREUZ, SECHS), k(HERZ, SECHS)];
    assert_eq!(gewinner(Spielart::Undenufe, &stich), 3);
    assert_eq!(gewinner(Spielart::Obenabe, &stich), 0);
    let stich = [k(SCHAUFEL, ASS), k(HERZ, ASS), k(HERZ, NELL), k(HERZ, KOENIG)];
    assert_eq!(gewinner(HERZ_TRUMPF, &stich), 2);
}

#[test]
fn kartenpunkte_152_in_jeder_spielart() {
    for n in 0..6 {
        let art = Spielart::aus_nummer(n);
        assert_eq!((0..36).map(|c| punkte(art, c)).sum::<u32>(), 152, "{art:?}");
    }
    assert_eq!(punkte(Spielart::Undenufe, k(0, SECHS)), 11);
    assert_eq!(punkte(Spielart::Undenufe, k(0, ASS)), 0);
    assert_eq!(punkte(Spielart::Undenufe, k(0, ACHT)), 8);
    assert_eq!(punkte(HERZ_TRUMPF, k(HERZ, ACHT)), 0);
}

#[test]
fn ansage_und_schieben() {
    assert_eq!(ansage(7 + 5, 0), Spielart::Undenufe);
    assert_eq!(ansage(13, 6 + 4), Spielart::Obenabe);
}

#[test]
fn ganze_spiele_157_punkte_und_jede_karte_einmal() {
    let mut x = 12345u64; // einfacher Zufall (LCG)
    let mut zufall = || {
        x = x.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        x >> 33
    };
    for nr in 0..20_000u64 {
        let mut besitzer: Vec<usize> = (0..36).map(|i| i % 4).collect();
        for i in (1..36).rev() {
            besitzer.swap(i, zufall() as usize % (i + 1));
        }
        let mut haende = [0; 4];
        for (c, &s) in besitzer.iter().enumerate() {
            haende[s] |= bit(c);
        }
        let e = Eingabe {
            haende,
            vorhand: nr as usize % 4,
            r1: zufall(),
            r2: zufall(),
            zufall: std::array::from_fn(|_| zufall()),
        };
        let v = spiele(&e);
        assert_eq!(v.zuege[0].sitz, e.vorhand);
        assert_eq!(v.zuege[35].punkte.iter().sum::<u32>(), 157);
        assert!(v.zuege.iter().all(|z| besitzer[z.karte] == z.sitz && z.erlaubt & bit(z.karte) != 0));
        assert_eq!(v.zuege.iter().fold(0, |a, z| a | bit(z.karte)), (1 << 36) - 1);
    }
}

#[test]
fn austauschformat() {
    // Sitz s hält die ganze Farbe s; Schaufel Trumpf, Vorhand Sitz 1, alle z = 0.
    let besitzer: Vec<String> = (0..36).map(|c| (c / 9).to_string()).collect();
    let zeile = format!("{} 1 6 0{}", besitzer.join(" "), " 0".repeat(36));
    let mut text = String::new();
    schreibe(&spiele(&lies(&zeile).unwrap()), &mut text);
    // Sitz 0 sticht mit der Schaufel-6, danach spielt er aus.
    assert!(text.starts_with(
        "0 1:3fe00:9:0:0 2:7fc0000:18:0:0 3:ff8000000:27:0:0 0:1ff:0:0:0 0:1fe:1:0:0 "
    ), "{text}");
    assert!(text.ends_with(":157:0\n"));
    assert!(lies("1 2 3").is_err());
}
