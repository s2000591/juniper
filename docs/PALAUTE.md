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
7. **MS-20-suodin liian kesy** verrattuna alkuperäiseen (resonanssin kirkuna ja särö). Katsotaan, kun ehditään.
8. **Sub-oskillaattori:** "kiva jos saat johonkin ängettyä, riittää pelkkä kantti". Huom: Juniperissa on jo SUB
   (MIKSERI: SUB + SUB-OKT −1 / −2, kantti). Tarkistetaan, tarkoittiko käyttäjä toista synaa (esim. Happo).
9. **"Kolme kappaletta muuttuu helposti pelkäksi kohinaksi, jos FM on yli 0,5"**: tarkennettava, mikä ääni / plugin.
10. **Exciter-efekti** (käyttäjä 4.12.). **Tehty v0.6.0.**
11. **Moduulien sijoittelun logiikka** (käyttäjä 4.12.). **Tehty v0.6.0:** neljä riviä signaalin kulun mukaan.
