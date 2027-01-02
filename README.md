# Juniper

Polyfoninen VA-syntikka (VST3 + Standalone, Windows) Junon hengessä: kaksi Juno-tyylistä DCO:ta, sub, sync,
PWM, kaksi LFO:ta, kaikki [kirjaston](https://github.com/s2000591/kirjasto) suotimet ja perusefektit sekä
säädettävä analogisuus. Hoover onnistuu, ja padit, brassit, bassot ja liidit myös.

Suotimet, särö, phaser, delay, kaiku ja turvaketju tulevat kirjastosta (submodule `lib/kirjasto`).
Kloonaa `git clone --recursive`.

## Presettiselain · 0.14.0

Avaa **SELAA** presetin nimen vierestä. **KOKO PRESET** vaihtaa koko ohjelman efekteineen. **KERROS A** ja **KERROS B** lataavat vain valitun kerroksen soinnin. Kerrosvalinnassa on 110 sointia ja kokonaisissa preseteissä 113 ohjelmaa. Kytke **A + B** päälle ja soita uusi nuotti kuullaksesi myös B:n.

Hae nimellä, ohjelmanumerolla tai tyypillä, esimerkiksi Pad, Bass, Bells tai Duo. Voit rajata hakua myös pankin ja tyypin valikoilla. Tähti lisää ohjelman paikallisiin suosikkeihin. Favourites rajaa listan suosikkeihin ja Reset poistaa rajaukset. Nuolinäppäimet ylös ja alas vaihtavat ääntä heti, samoin yläpalkin nuolet selaimen ollessa auki. Random arpoo tuloksista. Esc tai Close sulkee selaimen ja jättää valinnan voimaan. Tallenna muokkaukset ennen vaihtoa.

Selaimessa käytetään kirjaston ProgramBrowser-komponenttia. Aiemman version lähdekoodin kanssa palauta myös sitä vastaava alirepon versio (git submodule update --init). Ohjelmanumerot, parametrit ja projektin tallennusmuoto säilyvät. Paikallinen UiShot tarkisti kokonaisten ohjelmien ja erillisten kerrosten vaihdot, äänten määrät sekä sekoitussuhteen säilymisen. DAW-käyttöä ei ole tarkistettu käsin.

## Kevennys ja Kuikka · 0.13.0

Raskaimmat presetit kevenivät (osuus yhdestä ytimestä, pilvikone): "Kaukainen tähti" 63 → 24 %, "Pimeä drone" 48 → 21 %, "Rave-molli" 35 → 30 %. Kaikkien keskiarvo laski noin kymmenesosan, ja plugini avautuu nopeammin. Moottorikokeessa 108 presettiä 113:sta on bitilleen samoja ja loput eroavat alle −129 dB. Ei kokeiltu DAWissa.

Uusi suodintyyppi **Kuikka LP** on listan lopussa. Sen LUONNE on Varjo: matala pohja, joka kuuluu, kun cutoff on kolme kertaa sävelen taajuus. Vanhat presetit ja projektit toimivat. Jos olet piirtänyt DAWiin automaatiota suotimen **tyypille**, tarkista se, koska lista piteni yhdellä.

## Näytöt · 0.12.0

**Verhot** näyttää muokattavan kerroksen ENV 1:n ja ENV 2:n. Vedä rengasta vaakasuunnassa säätääksesi aikaa ja pystysuunnassa säätääksesi väli- tai pitotasoa. Nousuhuippu ja vapautuksen pää liikkuvat vaakasuunnassa, pidon loppu pystysuunnassa. Väliaika-liuku ottaa ylimääräisen pisteen käyttöön ja poistaa sen. Isoissa näytöissä kunkin vaiheen leveys kasvaa logaritmisesti. Yläpalkin A/B-vertailu on lineaarinen. Pidon leveys on vakio.

Valopiste näyttää kerroksen viimeksi alkaneen aktiivisen äänen vaiheen ja todellisen verhotason. Kesken nousun vapautettu nuotti, analogisuus ja morph voivat erottaa sen peruskäyrästä. Äänimoottorista luetaan vain pisteiden koordinaatit.

**Soitto** näyttää pääsuotimen arvioidun vasteen 20 Hz – 20 kHz (pystyasteikko +18 … −54 dB). Se perustuu erillisen suodinmallin pieneen impulssiin ilman nuottikohtaista modulaatiota, HPF:ää tai efektejä. Epälineaariset ja ajassa muuttuvat mallit reagoivat eri tavoin eri tulotasoilla. Efektinäytön palkit näyttävät säätöjen määrät.

## Verhot · 0.11.0

Avaa **113 Alpha: Aallokko** ja valitse **Verhot**. Ylhäällä ENV 1 ohjaa mm. suodinta ja FM:ää, alhaalla ENV 2 äänenvoimakkuutta. Väliaika lisää nousuhuipun jälkeen lineaarisen siirtymän välitasolle. Tasaus vie siitä pitotasolle. Kokeile välitasoa pidon alapuolella saadaksesi toisen nousun. Alle 1 ms ohittaa välivaiheen. Vapautus alkaa heti koskettimen noustessa.

Käyrät näyttävät muokattavan kerroksen perusasetukset. Pito on piirretty vakiomittaisena. Verhot-sivun kuvat skaalautuvat erikseen, yläpaneelin A ja B käyttävät yhteistä aika-asteikkoa. Soitto- ja Liike-sivuilla on samat pienoiskuvat.

**112 Dual: Lasikehä** esittelee Dual Sinen. Verhot-sivun oikeassa reunassa kummallakin DCO:lla on siniin vaiheistettu osasävel 2–12. Lisätaso on suhteessa Sini-liukuun. Kuvassa näkyy siniosuus ilman ulkoista FM:ää, PWM:ää ja korkeiden sävelten vaimennusta. Uudet toiminnot ovat vanhoissa soundeissa pois päältä. Paneeli näyttää vanhan säädinpankin.

## Duo · 0.10.0

Avaa **Duo: Kiertorata**. Jääkide syttyy heti ja Avaruusasema aukeaa sen alla.
Vasemman näytön ohjelmavalinta vaihtaa koko presetin. Alarivin näytössä ovat molempien
kerrosten lähtösoundit. Muokkaukset säilyvät projektissa. Näyttöön jää lähtösoundin nimi.

- **A / B** valitsee muokattavan kerroksen. **Lataa sointi** hakee siihen pankista
  äänenmuodostuksen ilman efektejä. Toisen kerroksen asetukset jäävät paikoilleen.
- **A + B** kytkee B:n soimaan seuraavasta nuotista alkaen. Kytkin pois soittaa pelkkää A:ta.
  **MIX** liukuu A:sta B:hen ennen yhteistä efektiketjua. Keskellä kumpikin kuuluu puolella
  amplitudilla. Kaksoisnapsautus palauttaa keskelle. B:n muokkaaminen onnistuu myös mykistettynä.
- Näytön oranssi viiva piirtää A:n ja vihreä B:n voimakkuusverhon. Kuva on suuntaa antava,
  pitojakso on vakiopituinen. Nupin arvo näyttää perusasetuksen myös morphin aikana.
- **Soitto**, **Oskillaattorit** ja **Liike** ovat pikavalintoja samoihin parametreihin.
  **Koko paneeli** sisältää myös efektit ja soiton asetukset. Oskillaattorin merkintä FM
  kertoo moduloinnista silloinkin, kun sen suora mikseritaso on nolla.

Molemmilla kerroksilla on oma polyfonia, DCO:t, LFO:t, suodin, verhot ja unison.
Sointumuisti ja arp syöttävät samoja nuotteja kummallekin. Sointumuisti noudattaa A:n
soittotilaa. Efektit, exciterin ohjaus LFO 1:stä (A), lähtötaso ja turvaketju ovat yhteisiä.
Vanha morph muuttaa A:ta, yhteisiä säätimiä ja MIXiä. Se ei ylikirjoita B:n sointia.
B:n automaatiotunnukset alkavat B_. Vanhojen parametrien järjestys ja ohjelmanumerot säilyvät.
Kahdella kerroksella polyfonia ja laskentakuorma voivat lähes kaksinkertaistua.

Lisäksi **Duo: Kuparikello** yhdistää Kupariverhon ja Hopeakellon.
**Duo: Revontulet** yhdistää Valoverhon ja Kupariverhon.

## Alpha PWM · 0.9.1

Valitse **Alpha: PWM-saha** tai **Alpha: Kupariverho** ja avaa **Koko paneeli**.
Kummankin DCO:n **ALPHA** vaihtaa kolmannen aallon rakennetta. Nosta kolmatta liukua,
säädä Leveyttä ja lisää PWM:ää. Tavallinen saha ja SUPER toimivat itsenäisesti.
Yleisnäkymässä kolmas aalto näkyy nimellä tupla tai Alpha PWM. Vanhoissa ohjelmissa
molemmat kytkimet ovat pois.

Tupla summaa kaksi sahaa. Alpha katkoo yhden rampin kaksi kertaa jaksossa ja vähentää
sen tasakomponentin. Mallin lähtökohta on [Alpha Juno 2:n Saw 3:n oskilloskooppihavainto](https://www.kvraudio.com/forum/viewtopic.php?start=60&t=420194).
Portin vaihe, vahvistus ja pulssinleveyden säätöalue ovat Juniperin omia valintoja.

Vertailu: anna engine_test --render -komennolle presetiksi "Alpha: PWM-saha",
"Hoover (Alpha)" tai "Alpha: Kupariverho" ja WAV-polun jälkeen aj-a (Tupla) tai
aj-b (Alpha). Vain DCO 1:n ALPHA vaihtuu. Windows-koonnin Juniper-UI sisältää
molemmat näkymät Kupariverholla.

## Yleisnäkymä · 0.9.0

Avausnäkymässä on 24 säädintä. Näet kummankin DCO:n aaltomuodot, FM-reitin, unisonin,
suodinmallin, morphin ja efektit. Arvot näyttävät A-asetukset. Koko paneeli ja Yleisnäkymä
vaihtavat näkymää samoilla säätimillä. Alla on aiemman version koko paneeli.

![Juniper](docs/ui.png)

**Loiste** on itsenäinen äänilähde ennen suodinta. Kuusi hiukan eri vireisiin viritettyä
siniparia seuraa kosketinta oktaaveittain (+1…+6). Ylimmät parit vaimenevat ennen
Nyquist-taajuutta. Leveys toimii jo unisonilla 1. ENV 1 ja kosketusvoimakkuus muotoilevat
tasoa. Kun molemmat DCO:t ovat kiinni, Loiste voi yhä soida. Oletusarvo 0 ohittaa sen.

Kokeile pankin lopusta **Avaruusasema** (supersaha), **Valoverho** (PWM ja FM),
**Jääkide** (yksi ääni) ja **Hopeakello** (kaksi unisonikerrosta). Vedä Loiste nollaan
kuullaksesi pelkän pohjan. Pidennä ENV 1:n laskua, jos haluat kellon kirkkauden säilyvän.

## Ääniketju

arpeggiaattori → chord memory → DCO 1 + DCO 2 (unison 1–7) + sub + kohina → HPF → suodin → VCA → särö → saturaatio → Juno-chorus → phaser → exciter → delay → kaiku → turvaketju

Käyttöliittymän rivit seuraavat samaa kulkua: 1) ääni syntyy (sävel, DCO:t, mikseri), 2) ääni muotoutuu (suodin ja sen
verho, VCA, äänet), 3) modulaatio ja soitto (LFO:t, sointu, arpeggiaattori), 4) efektiketju äänen järjestyksessä.
Jokaisen valikon vieressä on ◀ ▶ (edellinen / seuraava). LUONNE himmenee suotimilla, jotka eivät käytä sitä.

| Osa | Säätimet | Huom. |
|---|---|---|
| DCO 1 ja 2 | Saha, Pulssi, Tupla, Leveys, PWM, PWM-lähde, Oktaavi 32'–2', Vire, Hieno | Aallot sekoitetaan tasoilla kuten Junossa kytkimillä. **Tupla** on Alpha Junon inspiroima PWM-saha: kaksi sahaa, joiden välimatka seuraa leveyttä (leveys 0 = oktaavi ylös). PWM:llä se sahaa ja kuoroilee, ja siitä syntyy hooverin pinta. Kaikki reunat ja sync-hypyt ovat PolyBLEP-korjattuja |
| Supersaha | SAHA/SUPER kummassakin DCO:ssa, S-DET ja S-MIX mikserissä | Kirjaston `kfx::Supersaw`: JP-8000-henkinen 7 sahan supersaha (Szabon suhteet ja tasokäyrät, JP:n detune-käyrä, vapaat vaiheet). Korvaa DCO:n sahan, ja sahan taso säätää sen voimakkuutta. Toimii myös unisonin ja syncin kanssa |
| Sync | päälle/pois | DCO 2 synkronoituu DCO 1:een. Pitch-envelope kohteella "2" tekee klassiset sync-pyyhkäisyt |
| Mikseri | DCO 1, DCO 2, Sub (−1 / −2 okt), Kohina, S-DET, S-MIX, ALIAS, ALKUVAIHE | **ALKUVAIHE** uudella nuotilla (legato jatkaa aina): VAP = vapaa kuten Junossa (isku vaihtelee), REUNA = DCO:t, supersaha ja sub alkavat joka kerta sahan reunasta (terävä, aina samanlainen isku, esim. psytrance-basso kickin perään), NOLLA = pehmeä napsuton alku. Unisonin kopiot alkavat kiinteistä, eri kohdista. **ALIAS** poistaa oskillaattorien kaistarajauksen: korkeat yläsävelet laskostuvat (lofi-kiilto), ja supersaha menee JP-8000-tilaan (naiivit sahat ja ylipäästö perustaajuudella kuten alkuperäisessä) |
| Saturaatio | Malli, SAT, LUONNE (SÄRÖ / SATURAATIO -osio) | Särön jälkeen, ennen chorusta. Kirjaston `kfx::Saturaatio`: **Nauha** (hystereesi ja esikorostus, LUONNE = alibias), **Putki** (parilliset harmoniset, LUONNE = biasin siirtymä), **Muuntaja** (vain basso kyllästyy, LUONNE = jakotaajuus), **Konsoli** (hyvin lievä). SAT ei nosta hiljaisen signaalin tasoa; kova sointu puristuu. Pois = ohitus, viive pysyy samana |
| Sävel | Glide (Pois / Aina / Legato), Pitch-env (määrä ±48 st, aika, kohde), Bend-alue, Modpyörä → vibrato | |
| LFO 1 ja 2 | Muoto (sini, kolmio, sahat, kantti, S&H), Nopeus tai tahti, Viive (Junon LFO delay), Vaihe (vapaa / nuotti), → sävel, → cutoff, → taso | Vapaa = yksi yhteinen LFO kaikille äänille, Nuotti = jokaisella äänellä oma, joka alkaa nuotin alussa |
| HPF | 0–3 | Junon kytkin: 0 = bassokorostus, 1 = ohi, 2 ja 3 ohentavat |
| Suodin | Tyyppi, Cutoff, Reso, Drive, Env (±), Seuranta, Velocity, Luonne | Tyypit: IR3109 (Juno), Moog, SEM, MS-20 (Korg35), MS-20 (OTA), MRG LPF/a, Polivoks, Wasp, Steiner-Parker, VCS3, Z-plane, Serge VCFQ, Kumiankka (303), Villapaita, Katkarapu LP/BP/HP, Avaruusradio, Muovi 12 dB / 24 dB / Moog (2002), Kuikka LP. **Luonne** = SEM:n LP-lovi-HP, Z-planen morph, Villapaidan acid, Avaruusradion mutina, Kuikan Varjo. Avaruusradiossa cutoff valitsee vokaalin ja Drive heikentää kuuluvuutta. **Muovi (2002)** on tahallisesti 2000-luvun alun SynthEdit- ja freeware-aikakauden digitaalinen suodin vertailukohdaksi: biquad suorassa muodossa tai musicdsp-Moog, kertoimet 32 näytteen välein (porrastuu moduloidessa), ei saturaatiota, kova leikkaus |
| ENV 1 | ADSR | Suotimelle ja PWM:lle |
| ENV 2 / VCA | ADSR, Velocity | |
| Äänet | Tila (Poly / Mono / Legato), Ääniä 1–16, Unison 1–7, Detune, Leveys, Analog | Varastetut äänet häivytetään 4 ms:ssä (ei naksausta). Sustain-pedaali toimii. **Stereo-unison** (Nord Lead 3:n hengessä): kopioiden paikka stereokuvassa ei seuraa viritystä, vaan ±-parit vuorottelevat puolia, joten kumpaankin kanavaan tulee sekä alas että ylös viritettyjä kopioita. DCO 2 on DCO 1:n peilikuva, jokaisella äänipaikalla on oma pieni detune-poikkeama, ja kopiot alkavat satunnaisesta vaiheesta. Monosumma ei muutu |
| Särö | Tyyppi (kirjaston pedaalimallit), Särö, Sävy, Mix | |
| Chorus | I, II, I+II | Kirjaston `kfx::JunoChorus`, Juno-60:n BBD-chorus: I 0,51 Hz, II 0,86 Hz, molemmat yhdessä 9,75 Hz:n värinä |
| Phaser | Määrä, Nopeus (tempo), Feedback | |
| Exciter | Määrä, Taajuus 1–10 kHz | Diskanttikaista (24 dB/okt) normalisoidaan verhoseuraajalla, särötetään (parittomat + parilliset) ja lisätään takaisin: uusia yläsäveliä myös tummaan ääneen, tasosta riippumatta. Phaserin jälkeen, ennen delayta ja kaikua. 0 = ohi |
| Delay | Aika (tempo), Tila (stereo / ping-pong / ristiin), Feedback, Mix | |
| Kaiku | Tyyppi, Pituus, Mix, Leveys | Kirjaston kaiut: **Sali** (FDN-halli), **Levy** (Dattorro), **Huone** (varhaiset heijastukset), **Jousi** (jousikaiku), **Musta aukko** (valtava moduloitu tila), **Meri** (iso halli). Pituus skaalaa kunkin tyypin omaa aluettaan. **Leveys** kaventaa vain kaikua (0 = mono), kuiva ääni pysyy ennallaan |
| Arpeggiaattori | ARP, LATCH, Tila (ylös, alas, ylös-alas, satunnainen, soittojärjestys), Tahti (1/4–1/32, T = trioli), Oktaavit 1–4, Gate | Isännän tempo; isännän soittaessa askeleet osuvat tahtiin, muuten ensimmäinen heti. Soittaa chord memoryn kautta (arpeggioidut soinnut). LATCH: ote jää soimaan, uusi ote korvaa |
| Chord memory | Sointu (Pois, Kvintti, Oktaavi, Kvintti + okt, Duuri, Molli, Duuri 7, Molli 7, Sus2, Sus4, Molli 9 (rave), Kvartit, Molli + okt, Duuri + okt, Oma), Oma 1–3 | Yksi kosketin soittaa koko soinnun, kuten 90-luvun rave- ja trance-stabeissa. Toimii poly-tilassa; jokainen sävel vie oman äänen. **Oma** = lisäsävelet OMA 1–3 -säätimistä (±24 st, 0 = ei käytössä) |

**Analogisuus** (0 = digitaalisen tarkka): jokaisella 24 äänipaikalla on oma pysyvä "äänikortti" (pieni virityksen,
cutoffin, verhojen ja pulssin leveyden poikkeama), ja nuotit kiertävät äänipaikkojen läpi kuten oikeassa
polysyntikassa. Lisäksi oskillaattorit ryömivät hitaasti ja suotimissa on komponenttihajontaa.

Modulaatiopyörä lisää LFO 1:n vibratoa, pitch bend toimii, ja sustain-pedaali (CC64) pitää äänet soimassa.

## Presetit

Näytteet on renderöity moottorista (`tests/engine_test.cpp`), ja tasot on normalisoitu karkeasti samoiksi.

| # | Nimi | Näyte |
|---|---|---|
| 1 | Init | [`p00_init.mp3`](samples/p00_init.mp3) |
| 2 | Hoover | [`p01_hoover.mp3`](samples/p01_hoover.mp3) |
| 3 | Hoover tumma | [`p02_hoover_tumma.mp3`](samples/p02_hoover_tumma.mp3) |
| 4 | Hoover-kuoro | [`p03_hoover_kuoro.mp3`](samples/p03_hoover_kuoro.mp3) |
| 5 | Hoover-basso | [`p04_hoover_basso.mp3`](samples/p04_hoover_basso.mp3) |
| 6 | Juno-padi | [`p05_juno_padi.mp3`](samples/p05_juno_padi.mp3) |
| 7 | Lämmin matto | [`p06_lammin_matto.mp3`](samples/p06_lammin_matto.mp3) |
| 8 | Jousisto | [`p07_jousisto.mp3`](samples/p07_jousisto.mp3) |
| 9 | Analogijouset | [`p08_analogijouset.mp3`](samples/p08_analogijouset.mp3) |
| 10 | Unison-padi | [`p09_unison_padi.mp3`](samples/p09_unison_padi.mp3) |
| 11 | Hengittävä PWM | [`p10_hengittava_pwm.mp3`](samples/p10_hengittava_pwm.mp3) |
| 12 | Pakkasmatto | [`p11_pakkasmatto.mp3`](samples/p11_pakkasmatto.mp3) |
| 13 | Talviyö | [`p12_talviyo.mp3`](samples/p12_talviyo.mp3) |
| 14 | Lasipadi | [`p13_lasipadi.mp3`](samples/p13_lasipadi.mp3) |
| 15 | Z-plane-kuoro | [`p14_z_plane_kuoro.mp3`](samples/p14_z_plane_kuoro.mp3) |
| 16 | Kuiskaava padi | [`p15_kuiskaava_padi.mp3`](samples/p15_kuiskaava_padi.mp3) |
| 17 | Pimeä drone | [`p16_pimea_drone.mp3`](samples/p16_pimea_drone.mp3) |
| 18 | Goa-padi | [`p17_goa_padi.mp3`](samples/p17_goa_padi.mp3) |
| 19 | Trancegate-padi | [`p18_trancegate_padi.mp3`](samples/p18_trancegate_padi.mp3) |
| 20 | SEM-pyyhkäisy | [`p19_sem_pyyhkaisy.mp3`](samples/p19_sem_pyyhkaisy.mp3) |
| 21 | Muistojen tausta | [`p20_muistojen_tausta.mp3`](samples/p20_muistojen_tausta.mp3) |
| 22 | Juno-brass | [`p21_juno_brass.mp3`](samples/p21_juno_brass.mp3) |
| 23 | Hyppy-brass | [`p22_hyppy_brass.mp3`](samples/p22_hyppy_brass.mp3) |
| 24 | Paksu brass | [`p23_paksu_brass.mp3`](samples/p23_paksu_brass.mp3) |
| 25 | Hidas brass | [`p24_hidas_brass.mp3`](samples/p24_hidas_brass.mp3) |
| 26 | Juno-kosketin | [`p25_juno_kosketin.mp3`](samples/p25_juno_kosketin.mp3) |
| 27 | Sähköpiano | [`p26_sahkopiano.mp3`](samples/p26_sahkopiano.mp3) |
| 28 | Pluck | [`p27_pluck.mp3`](samples/p27_pluck.mp3) |
| 29 | Arpeggio-pluck | [`p28_arpeggio_pluck.mp3`](samples/p28_arpeggio_pluck.mp3) |
| 30 | Puupluck | [`p29_puupluck.mp3`](samples/p29_puupluck.mp3) |
| 31 | Klavi | [`p30_klavi.mp3`](samples/p30_klavi.mp3) |
| 32 | Cembalo | [`p31_cembalo.mp3`](samples/p31_cembalo.mp3) |
| 33 | Urut | [`p32_urut.mp3`](samples/p32_urut.mp3) |
| 34 | Soittorasia | [`p33_soittorasia.mp3`](samples/p33_soittorasia.mp3) |
| 35 | Kellot | [`p34_kellot.mp3`](samples/p34_kellot.mp3) |
| 36 | Sync-liidi | [`p35_sync_liidi.mp3`](samples/p35_sync_liidi.mp3) |
| 37 | Sync-kirkuja | [`p36_sync_kirkuja.mp3`](samples/p36_sync_kirkuja.mp3) |
| 38 | Goa-liidi | [`p37_goa_liidi.mp3`](samples/p37_goa_liidi.mp3) |
| 39 | Trance-liidi | [`p38_trance_liidi.mp3`](samples/p38_trance_liidi.mp3) |
| 40 | PWM-liidi | [`p39_pwm_liidi.mp3`](samples/p39_pwm_liidi.mp3) |
| 41 | Chip-liidi | [`p40_chip_liidi.mp3`](samples/p40_chip_liidi.mp3) |
| 42 | Chip-kantti | [`p41_chip_kantti.mp3`](samples/p41_chip_kantti.mp3) |
| 43 | Huilu | [`p42_huilu.mp3`](samples/p42_huilu.mp3) |
| 44 | Moog-liidi | [`p43_moog_liidi.mp3`](samples/p43_moog_liidi.mp3) |
| 45 | MS-20-kirkuja | [`p44_ms_20_kirkuja.mp3`](samples/p44_ms_20_kirkuja.mp3) |
| 46 | Polivoks-ärjy | [`p45_polivoks_arjy.mp3`](samples/p45_polivoks_arjy.mp3) |
| 47 | Steiner-kirkuna | [`p46_steiner_kirkuna.mp3`](samples/p46_steiner_kirkuna.mp3) |
| 48 | Särö-liidi | [`p47_saro_liidi.mp3`](samples/p47_saro_liidi.mp3) |
| 49 | Juno-basso | [`p48_juno_basso.mp3`](samples/p48_juno_basso.mp3) |
| 50 | Sub-basso | [`p49_sub_basso.mp3`](samples/p49_sub_basso.mp3) |
| 51 | Pulssibasso | [`p50_pulssibasso.mp3`](samples/p50_pulssibasso.mp3) |
| 52 | Moog-basso | [`p51_moog_basso.mp3`](samples/p51_moog_basso.mp3) |
| 53 | Goa-rulla | [`p52_goa_rulla.mp3`](samples/p52_goa_rulla.mp3) |
| 54 | Acid-basso | [`p53_acid_basso.mp3`](samples/p53_acid_basso.mp3) |
| 55 | Reese | [`p54_reese.mp3`](samples/p54_reese.mp3) |
| 56 | Synkkä Reese | [`p55_synkka_reese.mp3`](samples/p55_synkka_reese.mp3) |
| 57 | Sync-basso | [`p56_sync_basso.mp3`](samples/p56_sync_basso.mp3) |
| 58 | Tuuli | [`p57_tuuli.mp3`](samples/p57_tuuli.mp3) |
| 59 | Laser | [`p58_laser.mp3`](samples/p58_laser.mp3) |
| 60 | Sireeni | [`p59_sireeni.mp3`](samples/p59_sireeni.mp3) |
| 61 | Avaruusradio | [`p60_avaruusradio.mp3`](samples/p60_avaruusradio.mp3) |
| 62 | Robottikuoro | [`p61_robottikuoro.mp3`](samples/p61_robottikuoro.mp3) |
| 63 | S&H-robotti | [`p62_s_h_robotti.mp3`](samples/p62_s_h_robotti.mp3) |
| 64 | Nousu | [`p63_nousu.mp3`](samples/p63_nousu.mp3) |
| 65 | Kosmos-pulssi | [`p64_kosmos_pulssi.mp3`](samples/p64_kosmos_pulssi.mp3) |
| 66 | JP-supersaha | [`p65_jp_supersaha.mp3`](samples/p65_jp_supersaha.mp3) |
| 67 | Supersaha-liidi | [`p66_supersaha_liidi.mp3`](samples/p66_supersaha_liidi.mp3) |
| 68 | JP-padi | [`p67_jp_padi.mp3`](samples/p67_jp_padi.mp3) |
| 69 | Supersaha-pluck | [`p68_supersaha_pluck.mp3`](samples/p68_supersaha_pluck.mp3) |
| 70 | Supersaha-hoover | [`p69_supersaha_hoover.mp3`](samples/p69_supersaha_hoover.mp3) |
| 71 | Euro-trance-sointu | [`p70_euro_trance_sointu.mp3`](samples/p70_euro_trance_sointu.mp3) |
| 72 | Rave-molli | [`p71_rave_molli.mp3`](samples/p71_rave_molli.mp3) |
| 73 | Kvinttistab | [`p72_kvinttistab.mp3`](samples/p72_kvinttistab.mp3) |
| 74 | Tumma stab | [`p73_tumma_stab.mp3`](samples/p73_tumma_stab.mp3) |
| 75 | Staccato-stab | [`p74_staccato_stab.mp3`](samples/p74_staccato_stab.mp3) |
| 76 | Ankara sointu | [`p75_ankara_sointu.mp3`](samples/p75_ankara_sointu.mp3) |
| 77 | Kaukainen tähti | [`p76_kaukainen_tahti.mp3`](samples/p76_kaukainen_tahti.mp3) |
| 78 | Trance-poly | [`p77_trance_poly.mp3`](samples/p77_trance_poly.mp3) |
| 79 | Korkeat jouset | [`p78_korkeat_jouset.mp3`](samples/p78_korkeat_jouset.mp3) |
| 80 | Kuohujouset | [`p79_kuohujouset.mp3`](samples/p79_kuohujouset.mp3) |
| 81 | Pörröjouset | [`p80_porrojouset.mp3`](samples/p80_porrojouset.mp3) |
| 82 | Faasijouset | [`p81_faasijouset.mp3`](samples/p81_faasijouset.mp3) |
| 83 | Pehmeä matto | [`p82_pehmea_matto.mp3`](samples/p82_pehmea_matto.mp3) |
| 84 | Rave-molli (yksi kosketin) | [`p83_rave_molli_yksi_kosketin.mp3`](samples/p83_rave_molli_yksi_kosketin.mp3) |
| 85 | Molli 9 -stab | [`p84_molli_9_stab.mp3`](samples/p84_molli_9_stab.mp3) |
| 86 | Avautuva seinä | [`p85_avautuva_seina.mp3`](samples/p85_avautuva_seina.mp3) |
| 87 | Punainen seinä | [`p86_punainen_seina.mp3`](samples/p86_punainen_seina.mp3) |
| 88 | Stereoseinä-liidi | [`p87_stereoseina_liidi.mp3`](samples/p87_stereoseina_liidi.mp3) |
| 89 | Hoover (Alpha) | [`p88_hoover_alpha.mp3`](samples/p88_hoover_alpha.mp3) |

Presetit 72–85 on sovitettu Old School Euphoria -näytepaketin (SampleRadar) sointuiskuihin ja jousiin
`tools/match.cpp`:llä: haku lähti Init-presetistä, LFO → sävel kiinnitettiin nollaan ja stabeille
annettiin itsestään vaimeneva verho (sustain 0), jotta ne toimivat nuotin pituudesta riippumatta.
Kaksi viimeistä käyttävät chord memorya, jolloin yksi kosketin soittaa koko rave-soinnun.

## Kääntäminen

GitHub Actions kääntää Windows-version jokaisesta pushista (artefakti `Juniper-Windows`). Kun
`CMakeLists.txt`:n versiolle ei vielä ole tagia, mainin build tekee myös julkaisun.

Moottorin testi ilman JUCEa (tasot, NaN:t, suodintasot, CPU, äänten varastaminen ja presettien WAVit):

```sh
g++ -O2 -std=c++17 -I Source -I lib/kirjasto/include tests/engine_test.cpp -o build/engine_test
build/engine_test build/out
```

Rakenne: `Source/Engine.h` (DSP, ei JUCEa), `Source/ParamDefs.h` (parametrit yhdessä paikassa),
`Source/Presets.h` (presetit), `Source/Params.h` (JUCE-layout), `Source/PluginEditor.*` (Juno-tyylinen käyttöliittymä).
Parametrien tunnisteita ei saa muuttaa, ja uudet valinnat lisätään aina listojen loppuun.

### Presettien sovitus näytteisiin (`tools/match.cpp`)

Työkalu hakee moottorin parametrit, joilla preset kuulostaa mahdollisimman paljon annetulta WAV-näytteeltä.
Se vertaa verhokäyrää (50 ms ikkunat), 1/3-oktaavispektriä kolmessa aikaikkunassa (0–0,3 s, 0,3–1 s, 1–3 s),
L/R-korrelaatiota ja sivu/keski-suhdetta, ja säätää parametreja (1+1)-evoluutiostrategialla.

```sh
g++ -O2 -std=c++17 -I Source -I lib/kirjasto/include tools/match.cpp -o build/match
build/match näyte.wav --notes 57,61,64 --gate 0.3 --secs 4 --seed "Init" \
    --params o1saw,o2saw,cutoff,reso,envAmt,e2r,rvMix,rvTime,gate --iters 500 \
    --fix o2semi=7 --name "Uusi stab" --out vertailu.wav
```

`--notes` on näytteen sointu, `--seed` aloituspreset, `--params` haettavat parametrit (`gate` = nuotin pituus),
`--set` antaa alkuarvoja ja `--fix` kiinnittää arvoja, joita ei haeta. Lopuksi se tulostaa valmiin `Presets.h`-rivin. Näytteitä ei lisätä repoon.

## Muutokset

- **5.12.2026, v0.8.0:** **MORPH** (modpyörä / aftertouch kohti tallennettua B-tilaa, ÄÄNET-osio), sinin LEVEYS =
  sisäinen FM (Dual Sine), delayn **DAMP**. Karsittu: sub-oktaavin valinta, LFO 1 -> cutoff ja LFO 2 -> exciter (LFO 1 =
  vibrato ja exciter, LFO 2 = cutoff). Uudet presetit morph-padi, morph-kello, dual sine -lead. docs/PALAUTE.md kohta 17.
- **5.12.2026, v0.7.0:** Nord Lead 3 -henkiset äänet (docs/PALAUTE.md kohta 16). DCO:ihin **sini** ja **kolmio**,
  uusi osio **FM / RENGAS** (FM: DCO 1 moduloi DCO 2:n sinin ja kolmion vaihetta; ENV 1 -> FM; rengasmodulaatio),
  **LFO 1 / 2 -> exciterin taajuus** (EXCIT.). Yhdeksän **Pohjoinen:**-presettiä (kirkkaat padit, FM-kellot, pluckit),
  sovitettu käyttäjän NL3-äänitteeseen mittaamalla.
- **5.12.2026, v0.6.3:** kirjaston suodin- ja efektiparannukset (kirjasto 1911dc1, mittaukset kirjaston
  `docs/suotimien-parannus.md`). **IR3109** (oletussuodin) on nyt viiveetön: resonanssi ja viritys pysyvät koko
  alueella (ennen resonanssi hiipui cutoffin noustessa, 8 kHz:ssä +2 dB vs. nyt +24 dB), joten korkean cutoffin ja
  reson presetit ovat hieman kirkkaampia. **Polivoks, Wasp, Steiner-Parker, VCS3** uudelleen rakennettu (viritys osuu,
  kevyempiä paitsi VCS3); VCS3 ja Polivoks lasketaan 4x-ylinäytteistettyinä, Z-plane 2x. **Särö** 8x-ylinäytteistettynä
  (laskostuminen -30...-60 -> -43...-104 dB), **saturaation nauhamalli** ilman aliharmonista rahinaa. Ilmoitettu
  viive 45 -> 100 näytettä (2,1 ms); särön ollessa pois päältä ääni viivästetään saman verran, joten viive pysyy
  samana (ennen ääni tuli 0,3 ms ilmoitettua aiemmin). Presettien tasot ennallaan (±0,9 dB), paitsi Kaukainen tähti
  (VCS3) -2,1 dB. Suoritinkuorma kasvaa hieman (IR3109 0,9 -> 1,4 % per ääni, särö 0,5 -> 2,6 %).
- **5.12.2026, v0.6.2:** uusi suodintyyppi **MRG LPF/a** (MRG Synthesizersin AS3320-suodin, "18 dB + 6 dB"; kirjasto
  600dde8), mitattu demovideon äänestä. Resonanssi ohentaa bassoa (ei kompensaatiota), DRIVE on moduulin GAIN: se
  kyllästyy nopeasti, lukitsee tason ja tuo basson takaisin. Neljännen navan etäisyys on arvio (ei mitattavissa
  äänitteestä). Uusi preset **MRG-happo**. Mittaus: kirjaston `docs/mrg-lpfa.md`.
- **4.12.2026, v0.6.1:** **MS-20-suodin uusiksi** oikean laitteen äänitteestä mitattuna (kirjasto 46087ac). Vanha malli
  kadotti resonanssin kokonaan normaalilla tasolla. Nyt kaksi tyyppiä: **MS-20 (Korg35)** (vanhempi: pehmeä, kohisee
  ANALOG-säätimen mukaan) ja **MS-20 (OTA)** (uudempi: resonanssi kovempi, rosoinen purske matalilla harmonisilla).
  Resonanssi reagoi tasoon: kova ääni painaa sitä, hiljainen päästää kirkumaan. Vanhat MS-20-presetit soivat nyt
  selvästi resonoivampina.
- **4.12.2026, v0.6.0:** testauspalaute (docs/PALAUTE.md). **Arpeggiaattori** (ARP-osio) ja **exciter** (efektiketjussa
  phaserin jälkeen). Käyttöliittymä neljään riviin signaalin kulun mukaan (ENV 1 suotimen vieressä, efektit omalla
  rivillään äänen järjestyksessä), liukusäätimien nupit tummiksi ja hieman pienemmiksi, nimet isommiksi,
  DCO:iden ja mikserin aallot kuvina, valikoihin ◀ ▶, LUONNE himmenee, kun suodin ei käytä sitä. Uusi preset
  **Hoover (Alpha)**, sovitettu Alpha Juno-2:n What the -patchiin (pääsävelen harmoniset, kaksi alaoktaavia, diskantti).
- **3.12.2026, v0.5.0:** **Saturaatio** särön jälkeen (nauha, putki, muuntaja, konsoli). Särö-osio levisi kahdella liukusäätimellä (ikkuna noin 1430 px leveä).
- **3.12.2026, v0.4.1:** käyttöliittymä kolmeen riviin, liukusäätimet harvemmassa ja nimet isommalla.
- **3.12.2026, v0.4.0:** mikseriin **ALKUVAIHE** (VAP / REUNA / NOLLA). Idea psytrance-kick + basso -videosta: kun basson
  oskillaattori alkaa joka nuotilla samasta kohdasta, basson ja kickin hännän summa on joka iskulla sama.
