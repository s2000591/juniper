# Pohjoinen – kirkkaat padit ja kähisevät kellot

25.12.2026 · Ideat Juniper 0.8.0:n pohjalta · [Aiempi palaute, kohdat 16–19](PALAUTE.md)

Tavoitteena on pitää paneeli ennallaan. Aloita rinnakkaispreseteistä ja vertaile niitä nykyisiin samalla äänekkyydellä. Säilytä vanhojen projektien sointi. Alla olevat asetukset ovat kuuntelukokeita. Niitä ei ole vielä arvioitu korvalla.

## Ensin nykyisillä säätimillä

### Kirkas padi, jonka yläpää elää

Kopioi [Pohjoinen-pankin](../Source/Presets.h#L425) kirkas padi. Pidä runko vakaana ja liikuta vain exciterin taajuutta. Vertaa samaa pitkää sointua ensin ilman liikettä ja sitten liikkeen kanssa.

| Säädin | Kokeiltava arvo |
|---|---|
| Exciter | 25–40 % |
| Exciterin taajuus | 4 500 Hz |
| LFO 1 | Sini, 0,08 Hz, retrigger pois |
| LFO 1 → Exciter | 0,6 oktaavia |
| Cutoff | 16–20 kHz |

Yksi kierros kestää 12,5 sekuntia ja käy noin 3–6,8 kHz:n välillä. Kuuntele, säilyykö sävelen runko paikallaan ja muuttuuko kirkkaus hitaasti ilman selvää wah-efektiä.

### Kähisevä kello, jossa on matalampi runko

Kokeile alkuperäisen rinnalla versiota, jossa subia nostetaan varovasti nollasta. Molemmat DCO:t ovat kolme oktaavia soitetun sävelen yläpuolella. Nykyinen sub soi oktaavin DCO 1:n alla, joten sekin jää kaksi oktaavia koskettimen yläpuolelle. Vertaa ensin alueella C2–C4. Presetin kommentti kuvaa vielä vanhaa kahden oktaavin subia, vaikka 0.8:ssa sub on tässä soundissa pois. Päivitä kommentti seuraavan preset-muutoksen yhteydessä.

## Pienet moottorikokeet

Kokeile yhtä muutosta kerrallaan. Oletusarvojen pitää säilyttää nykyinen sointi.

1. **Kolme erilaista kähinää.** Kokeile ensin kohinan vaimentamista ENV 1:n mukana, sitten pelkän kohinan ylipäästösuodatusta ennen mikseriä. Kolmannessa versiossa syötä pieni määrä kaistarajoitettua kohinaa DCO 2:n vaiheeseen. Kuuntele, erottuuko sihinä omana kerroksenaan vai sulautuuko se kellon osasäveliin. Tarkista myös ylärekisterin laskostuminen.
2. **Spread ja kohinan leveys.** Nyt [molemmat kanavat saavat saman kohinan](../Source/Engine.h#L574). Sekoita yhteistä ja kanavakohtaista kohinaa Spreadin mukana niin, että teho kanavaa kohti säilyy. Pidä sub keskellä. Tarkista monoyhteensopivuus ja se, ettei uusi satunnaislukujen käyttö muuta oskillaattorien alkuvaiheita.
3. **Kosketusvoimakkuus ja FM.** Skaalaa ENV 1:n osuutta FM:stä velocityllä. Hento isku jättää lasisen ytimen kuuluviin ja voimakas isku tuo metallisen alukkeen. Vertaa hiljaisia ja kovia iskuja myös samalla kuuntelutasolla.
4. **FM:n hillintä diskantissa.** Kähisevän kellon FM-indeksi on verhokäyrän huipulla 7,68 ja sustainissa noin 5,80. Kokeile loivaa indeksin pienennystä korkeilla koskettimilla. Säilytä matalien sävelten roso. Kuuntele, häviääkö mukana toivottua kähinää.
5. **Dual Sine myöhemmäksi.** Kokeile ensin kahden nykyisen DCO:n FM:ää. Sisäisen sinimodulaation vaihtoehtoja olisivat nykyisen 1:1:n lisäksi 2:1, 3:1, noin 1,414:1 ja 2,01:1. Ei-kokonaislukusuhteet vaativat modulaattorille jatkuvan vaiheen. Harkitse valintaa siniaallon pikavalikossa vain, jos sillä saa selvästi oman sointivärin.

## Morphauksen ajoitus

[PluginProcessor.cpp](../Source/PluginProcessor.cpp#L35) lähestyy tavoitetta 35 % jäljellä olevasta matkasta kerran audiolohkossa. 90 % ylittyy kuudennella päivityksellä. Kuusi lohkoa kestää 48 kHz:llä 64 näytteen puskurilla 8 ms ja 1 024 näytteellä 128 ms. Lisäksi modpyörän ja kanavapaineen tapahtumat luetaan vasta lohkon ensimmäisen parametripäivityksen jälkeen.

- Johda pehmennys kuluneesta ajasta kertoimella `1 − exp(−N / (fs · tau))`, jossa N on käsitellyn jakson pituus näytteinä ja tau aikavakio sekunteina.
- Päivitä morphin tavoite myös MIDI-tapahtuman kohdalla. Pitkissä lohkoissa tarkista erikseen liikkeen tasaisuus lyhyemmillä ohjausjaksoilla.
- Vertaa samaa modpyörä- ja paineautomaatiota puskureilla 64, 256 ja 1 024 sekä offline-renderöinnissä. Tarkista ajoitus, portaattomuus ja A/B-ääriasennot.
