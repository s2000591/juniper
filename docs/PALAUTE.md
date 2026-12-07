# Testauspalaute ja ideat (käyttäjä)

Käyttäjän testatessa keräämä lista. **Ei toteuteta ennen kuin käyttäjä antaa luvan** (bugit saa korjata heti, mutta
nekin kirjataan tähän). Kun kohta tehdään, merkitään versio perään.

## 4.12.2026

1. **Suotimen valintaan pienet edellinen / seuraava -kolmiot** (◀ ▶) valikon viereen. Nyt tyyppi vaihtuu vain
   valikosta, joten 19 suotimen läpikäynti korvalla on hidasta. **Tehty v0.6.0** (kaikki valikot, kiertää).
2. **Säätimet hieman pienemmiksi ja tekstit suuremmiksi**, tai osassa säätimiä teksti korvataan kuvalla, jos se on
   helpompi hahmottaa. Esimerkki: oskillaattorit (aaltomuodot pikkukuvina: saha, pulssi, sini, kohina jne.).
   **Tehty v0.6.0:** liukusäätimet lyhyemmiksi ja nupit pienemmiksi, nimet 13 px, DCO:iden SAHA / PULSSI / TUPLA ja
   mikserin SUB / KOHINA kuvina.
3. **Suotimen LUONNE pois käytöstä (himmennetty), kun valittu suodin ei käytä sitä.** Nykytila (Engine.h,
   `Filter::set`): LUONNE vaikuttaa vain tyyppeihin SEM (LP-lovi-HP), Z-plane (morph), Villapaita (acid) ja
   Avaruusradio (mutina). Muissa (IR3109, Moog, MS-20, Polivoks, Wasp, Steiner-Parker, VCS3, Serge, Kumiankka,
   Katkarapu, Muovi) säädin ei tee mitään. **Tehty v0.6.0.**

Käyttäjän kommentti: Juniper kuulostaa hyvältä, Muovi-suotimet ovat "hienoja aikansa tuotoksia".
4. **Yksinkertainen arpeggiaattori** (esim. UP / DOWN / UP-DOWN / RANDOM, nopeus tempoon, oktaavit 1-3, gate, latch). **Tehty v0.6.0.**
5. **Säätimien väri:** nyt vaaleanharmaat; tummemmat / taustaan paremmin sopivat. **Tehty v0.6.0** (grafiitti, raidan värinen viiva).
6. **Hoover-ääni mallina:** kuiva Alpha Juno -sample ("What The", Eric Persing). Ehdokas: Hardball Recordsin ilmainen
   Hoover Sound Bank (Alpha Juno 2, ei efektejä). Käyttäjä lataa ja liittää; analysoidaan kuten Pumin samplepaketit.
   **Tehty v0.6.0:** käyttäjä liitti Synthmanian B86 What the -demon. Löydös: pidetyissä kohdissa pääsävelen harmoniset
   ovat perustaajuuden 4:n kerrannaisissa, eli pääsävel soi kaksi oktaavia alimman sävelen yläpuolella; alla
   −1 ja −2 oktaavin osat. Vanha Hoover-preset: alaoktaavit ja diskantti puuttuivat (yli 4 kHz −20..−30 dB liian
   tumma), leveys liian suuri. Uusi preset Hoover (Alpha): ylä-spektri 1-10 kHz noin 2 dB:n sisällä, pääsävelen
   harmoniset 1-4 dB:n sisällä, PWM-pyörre 9,1 Hz (alkup. 9,5 Hz). Jää: −1 oktaavin osa noin 8 dB liian hiljaa
   (sub on jo täysillä) ja alkuperäinen on kapeampi (S/M −19 vs −12 dB).
7. **MS-20-suodin liian kesy** verrattuna alkuperäiseen (resonanssin kirkuna ja särö).
   **Tehty v0.6.1:** käyttäjän äänite (K35 ja OTA vuorotellen, YouTubesta). Syy: vanha malli leikkasi diodilla myös
   signaalitien, joten sahan tasolla resonanssi katosi (mitattu huippu 0 dB, kun oikeassa +20 dB). Uusi malli
   kirjastossa, kaksi tyyppiä. Tunnistus: K35 = 8 dB kohisevampi häntä, ei purskeita; OTA = 5 dB kovempi huippu,
   rosoiset purskeet. Äänitteen nuotit 39-78 s on soitettu myös ylipäästön läpi (basso −30 dB), ei suotimen ominaisuus.
8. ~~Sub-oskillaattori~~: oli jo olemassa (MIKSERI: SUB), käyttäjä ei ollut huomannut. Ei toimenpiteitä.
9. **Kolme kappaletta (newstuff-repo) hajosi kohinaksi FM > 0,5:llä:** korjattu kirjastossa (b0eb54a), newstuff v0.3.1.
10. **Exciter-efekti** (käyttäjä 4.12.). **Tehty v0.6.0.**
11. **Moduulien sijoittelun logiikka** (käyttäjä 4.12.). **Tehty v0.6.0:** neljä riviä signaalin kulun mukaan.
12. **MRG LPF/a suotimeksi** (käyttäjä 5.12., liitti demovideon äänen). **Tehty v0.6.2:** uusi tyyppi MRG LPF/a (ftype 20,
   kirjasto 600dde8) ja preset MRG-happo. Mitattu äänitteestä: ei bassokompensaatiota (päästökaista noin −13 dB demon
   resonanssilla), kova GAIN lukitsee tason ja tuo basson takaisin, kyllästys epäsymmetrinen. Ei mitattavissa: neljännen
   navan etäisyys (arvio: oktaavi). Tasokerroin 1,27 (reso 0,3:lla sama taso kuin IR3109). Ei kuunneltu: käyttäjän
   arvioitavana, erityisesti DRIVEn alue ja resonanssin käyrä. Mittaus: kirjaston docs/mrg-lpfa.md.
13. **Kirjaston suodin- ja efektiparannukset Juniperiin** (käyttäjä 5.12.). **Tehty v0.6.3** (kirjasto 1911dc1). Selvimmin
   muuttuneet presetit (mitattu, vanha -> uusi): Lasipadi, Arpeggio-pluck, Laser, Nousu (IR3109: painopiste +1,3...+1,9
   puolisäveltä), Staccato-stab ja Molli 9 -stab (Wasp: +3,7...+4,2 puolisäveltä, koska vanha Wasp soi ylhäällä matalalta),
   Kaukainen tähti (VCS3: -2,1 dB, +3,5 puolisäveltä), Pimeä drone (VCS3: diskantti -3,2 dB). Presettejä ei säädetty
   takaisin vanhoiksi: käyttäjän arvioitavana, kumpi kuulostaa paremmalta.

## 5.12.2026 (ideat)

14. **Exciter modulaatiokohteeksi** (käyttäjä 5.12.). **Tehty v0.7.0:** LFO 1 ja LFO 2 -> exciterin taajuus (± 3 oktaavia, EXCIT.-liukusäätimet LFO-osioissa; globaali LFO).
15. **DAMP-säädin delayhin** (käyttäjä 5.12.): kaikujen diskantin vaimennus. **Tehty v0.8.0** (DELAY: DAMP; 40 % = entinen kiinteä 7 kHz).

## 5.12.2026: Nord Lead 3 -äänet (v0.7.0)

16. **NL3-soundsetin äänet Juniperista** (käyttäjä lähetti äänitteen "NL3 Nordish Nature": "kirkkaat padit, kähisevät
    kellotyyppiset soundit ja pluckit"). Mitattu äänitteestä: kirkkaissa padeissa suodin on auki ja kirkkaus tulee tiheästä
    stereo-unisonista ja kohinasta (1-4 kHz vain 0,6 dB alle 250-1000 Hz:n); kellot ovat FM:ää (osasäveliä yli 11 kHz:iin,
    oktaavikerrannaiset korostuvat); pluckeissa kirkas isku kestää alle 50 ms. **Tehty v0.7.0:**
    - DCO 1 ja 2: **sini** ja **kolmio** (uudet liukusäätimet aaltojen rivissä).
    - **FM**: DCO 1 moduloi DCO 2:n sinin ja kolmion vaihetta (indeksi 0-12 rad, testissä Besselin funktioiden mukainen),
      **ENV 1 -> FM** (±), **rengasmodulaatio**. Uusi osio FM / RENGAS. Rajoitus: FM ei vaikuta DCO 2:n sahaan ja pulsseihin.
    - Presetit **Pohjoinen:** kirkas padi, ilmapadi, lasipadi, kähisevä kello, FM-kello, rengaskello, pluck, FM-pluck,
      kirkas pluck. Kaistojen tasapaino sovitettu äänitteen vastaaviin kohtiin (useimmat kaistat muutaman dB:n sisällä);
      ei kuunneltu korvalla. Kähisevä kello soitetaan matalalta (C2-C4): oskillaattorit ovat kolme oktaavia nuotin yläpuolella.
    - Ei tehty: NL3:n Dual Sine (oskillaattorin sisäinen 2-op FM, yhteensä 4 operaattoria), synkattu kohina, kohinan väri.

## 5.12.2026: kasvu hallintaan (v0.8.0)

17. **Juniper ei saa paisua** (käyttäjä 5.12.: "jatkaa kehitystä ilman että se paisuu liikaa kuin pullataikina"). Sovitut
    periaatteet: ulkoasun koko pysyy (ei uusia osioita), uusi ominaisuus mahtuu olemassa olevaan osioon tai korvaa jotain,
    yksi monikäyttöinen säädin mieluummin kuin monta, joka versiossa myös karsitaan. **Tehty v0.8.0:**
    - **MORPH** (ÄÄNET-osio): modpyörä tai aftertouch liu'uttaa kaikki liukusäätimet nykyisistä (A) tallennettuun B-tilaan
      (TALLENNA B / POISTA B). Taajuudet ja ajat liukuvat geometrisesti. B tallentuu projektiin; presetillä voi olla oma B.
    - **Sinin LEVEYS** = sisäinen FM 1:1 (Nord Lead 3:n Dual Sine -henkinen); PWM liikuttaa sitäkin. Ei uutta säädintä.
    - **DAMP** delayhin (korvaa kiinteän 7 kHz:n suotimen).
    - Karsittu: **sub-oktaavin valinta** (sub aina −1 okt), **LFO 2 -> exciter** ja **LFO 1 -> cutoff**: LFO 1 = vibrato ja
      exciter, LFO 2 = cutoff (8 presettiä käytti LFO 2:ta cutoffiin, 4 LFO 1:tä). Alkuvaihe jää (käyttäjä).
      Parametrit jäävät isännälle nimellä "(ei käytössä)", jotta vanhat projektit avautuvat.
    - Presettien siirrot: Steiner-kirkuna ja S&H-robotti LFO 1 -> LFO 2; Kosmos-pulssi LFO:t vaihdettu keskenään
      (tremolo LFO 1:een); Tuuli menetti nopean S&H-cutoff-liikkeen (0,4 okt), hidas pyyhkäisy jää; Hoover tumma ja
      Pimeä drone: sub nousee oktaavin; kähisevä kello: sub pois.
    - Uudet presetit: morph-padi, morph-kello (pyörä), dual sine -lead.

## 6.12.2026 (ideat)

18. **Paniikkinappi** (käyttäjä 6.12.): nappi, joka sammuttaa heti kaikki äänet (jumiin jääneet nuotit, pitkät hännät).
    Tehdään seuraavan kerran, kun Juniperiin tehdään muutoksia. Ei toteutettu vielä. Huomioita toteutukseen:
    kaikki äänet pois ilman naksahdusta (lyhyt häivytys), myös delayn ja kaiun hännät tyhjiksi; mahtuu olemassa olevaan
    osioon (kohta 17: ei uusia osioita).

## 7.12.2026 (ideat)

19. **Parametrien hienosäätö** (käyttäjä 7.12.: "parametrien hienosäätö esim shift pohjassa?"). Ei toteutettu vielä.
    Huomioita toteutukseen: Shift pohjassa vedettäessä säädin liikkuu esim. 1/10 normaalista (JUCE: Slider ottaa
    hienosäädön käyttöön `setVelocityBasedMode`n tai oman `mouseDrag`-skaalauksen kautta; JUCE:n oma Shift-vedon
    velocity-tila ei sellaisenaan anna tasaista hienojakoa). Sama myös hiiren rullalle. Ei vie tilaa (kohta 17).
    Mahdollisesti myös muihin syntikoihin (Vinegar / Happo, Pum).
