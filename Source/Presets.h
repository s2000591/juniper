#pragma once
// Tehdaspresetit (ei JUCEa). Jokainen preset luettelee vain oletuksista poikkeavat arvot
// (ParamDefs.h), arvot parametrin omissa yksiköissä. Valinnat = indeksi listassa:
//   oktaavi 0 = 32', 1 = 16', 2 = 8', 3 = 4', 4 = 2'   PWM-lähde 0 LFO1, 1 LFO2, 2 ENV1, 3 käsi
//   LFO-muoto 0 sini, 1 kolmio, 2 saha ylös, 3 saha alas, 4 kantti, 5 S&H
//   tahti 0 vapaa, 1 4 tahtia, 2 2 t, 3 1 t, 4 1/2, 5 1/4, 6 1/8, 7 1/16, 8 1/4T, 9 1/8T, 10 1/16T, 11 1/2., 12 1/4., 13 1/8.
//   suodin 0 IR3109, 1 Moog, 2 SEM, 3 MS-20, 4 Polivoks, 5 Wasp, 6 Steiner, 7 VCS3, 8 Z-plane, 9 Serge,
//          10 Kumiankka, 11 Villapaita, 12–14 Katkarapu LP/BP/HP, 15 Avaruusradio
//   äänitila 0 poly, 1 mono, 2 legato   glide 0 pois, 1 aina, 2 legato   chorus 0 pois, 1 I, 2 II, 3 I+II
//   delay-aika 0 1/16, 1 1/8T, 2 1/16., 3 1/8, 4 1/4T, 5 1/8., 6 1/4, 7 1/2T, 8 1/4., 9 1/2, 10 1 tahti
//   phaser 0 4 tahtia ... 4 1/4, 5 1/8, 6 1/16   kaiku 0 sali, 1 levy
#include <utility>
#include <vector>

namespace jp
{
enum Demo { dNote = 0, dChords, dMelody, dBass, dHoover };   // testirenderöinnin kuvio

struct Preset
{
    const char* name;
    Demo demo;
    int demoNote;
    std::vector<std::pair<const char*, float>> values;
};

inline const std::vector<Preset>& presets()
{
    static const std::vector<Preset> p {
        // ------------------------------------------------------------------ perus
        { "Init", dChords, 60, { { "volume", -7.5f } } },

        // ------------------------------------------------------------------ hooverit
        { "Hoover", dHoover, 48, {
            { "o1saw", 0 }, { "o1pwsaw", 1 }, { "o1pw", 0.2f }, { "o1pwm", 0.7f },
            { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2oct", 1 }, { "o2pw", 0.5f }, { "o2pwm", 0.4f }, { "o2pwmSrc", 1 },
            { "lvl2", 0.8f }, { "sub", 0.3f },
            { "glide", 0.12f }, { "penvAmt", -12 }, { "penvTime", 0.35f }, { "bend", 12 },
            { "l1rate", 3.5f }, { "l1retrig", 0 }, { "l2rate", 0.7f },
            { "cutoff", 5000 }, { "reso", 0.15f }, { "envAmt", 0.2f }, { "e1d", 0.8f }, { "e1s", 0.4f },
            { "e2a", 0.004f }, { "e2s", 1 }, { "e2r", 0.25f },
            { "vmode", 2 }, { "unison", 5 }, { "detune", 0.55f }, { "spread", 0.9f },
            { "chorus", 3 }, { "rvMix", 0.18f }, { "rvTime", 0.4f }, { "volume", 2.5f } } },
        { "Hoover tumma", dHoover, 43, {
            { "o1saw", 0.4f }, { "o1pwsaw", 1 }, { "o1pw", 0.35f }, { "o1pwm", 0.6f },
            { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2oct", 1 }, { "o2fine", -9 }, { "o2pwm", 0.5f }, { "o2pwmSrc", 1 },
            { "lvl2", 1 }, { "sub", 0.5f }, { "subOct", 1 },
            { "glide", 0.2f }, { "penvAmt", -7 }, { "penvTime", 0.5f }, { "bend", 12 },
            { "l1rate", 2.7f }, { "l1retrig", 0 }, { "l2rate", 0.4f },
            { "ftype", 1 }, { "cutoff", 2400 }, { "reso", 0.2f }, { "drive", 0.3f }, { "envAmt", 0.15f },
            { "e1d", 1.2f }, { "e1s", 0.5f }, { "e2s", 1 }, { "e2r", 0.35f },
            { "vmode", 2 }, { "unison", 7 }, { "detune", 0.6f }, { "spread", 1 },
            { "chorus", 3 }, { "distType", 1 }, { "dist", 0.35f }, { "distMix", 0.35f }, { "rvMix", 0.2f }, { "volume", -1 } } },
        { "Hoover-kuoro", dChords, 60, {
            { "o1saw", 0 }, { "o1pwsaw", 1 }, { "o1pwm", 0.8f },
            { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2oct", 3 }, { "o2pwm", 0.6f }, { "o2pwmSrc", 1 }, { "lvl2", 0.5f },
            { "penvAmt", -5 }, { "penvTime", 0.25f }, { "l1rate", 4.2f }, { "l1retrig", 0 }, { "l2rate", 0.9f },
            { "cutoff", 6000 }, { "e2a", 0.02f }, { "e2r", 0.8f },
            { "unison", 3 }, { "detune", 0.5f }, { "spread", 1 }, { "chorus", 3 }, { "rvMix", 0.25f }, { "rvTime", 0.6f } } },
        { "Hoover-basso", dBass, 36, {
            { "o1saw", 0 }, { "o1pwsaw", 1 }, { "o1pwm", 0.7f }, { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2oct", 1 }, { "o2pwm", 0.5f },
            { "o2pwmSrc", 1 }, { "lvl2", 0.9f }, { "sub", 0.6f },
            { "glide", 0.06f }, { "penvAmt", -12 }, { "penvTime", 0.12f },
            { "l1rate", 3 }, { "l1retrig", 0 }, { "l2rate", 0.6f },
            { "ftype", 1 }, { "cutoff", 900 }, { "reso", 0.2f }, { "envAmt", 0.35f }, { "e1d", 0.3f }, { "e1s", 0.2f },
            { "e2s", 1 }, { "e2r", 0.08f }, { "vmode", 2 }, { "unison", 3 }, { "detune", 0.45f }, { "spread", 0.5f },
            { "chorus", 3 }, { "volume", -2 } } },

        // ------------------------------------------------------------------ padit
        { "Juno-padi", dChords, 60, {
            { "o1saw", 0.8f }, { "o1pulse", 0.7f }, { "o1pw", 0.15f }, { "o1pwm", 0.55f },
            { "l1rate", 0.6f }, { "l1retrig", 0 }, { "sub", 0.25f },
            { "cutoff", 2600 }, { "reso", 0.12f }, { "envAmt", 0.12f }, { "e1a", 1.2f }, { "e1d", 2 }, { "e1s", 0.6f }, { "e1r", 2 },
            { "e2a", 0.7f }, { "e2s", 1 }, { "e2r", 2.2f }, { "velAmp", 0.2f },
            { "chorus", 2 }, { "rvMix", 0.25f }, { "rvTime", 0.65f }, { "volume", 0.5f } } },
        { "Lämmin matto", dChords, 60, {
            { "o2fine", 7 }, { "lvl2", 0.9f }, { "cutoff", 1500 }, { "reso", 0.1f }, { "envAmt", 0.1f },
            { "e1a", 1.5f }, { "e1s", 0.7f }, { "e1r", 2.5f }, { "e2a", 0.9f }, { "e2s", 1 }, { "e2r", 2.8f }, { "velAmp", 0.2f },
            { "analog", 0.55f }, { "chorus", 1 }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", -3.5f } } },
        { "Jousisto", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.3f }, { "o1pwm", 0.5f }, { "l1rate", 0.8f }, { "l1retrig", 0 },
            { "o2oct", 3 }, { "o2fine", 5 }, { "lvl2", 0.45f },
            { "hpf", 2 }, { "cutoff", 4200 }, { "e2a", 0.35f }, { "e2s", 1 }, { "e2r", 1.1f },
            { "l2shape", 0 }, { "l2rate", 5.5f }, { "l2delay", 0.9f }, { "l2retrig", 1 }, { "l2pitch", 0.12f },
            { "velAmp", 0.3f }, { "chorus", 2 }, { "rvMix", 0.22f }, { "volume", -4.5f } } },
        { "Analogijouset", dChords, 60, {
            { "o2fine", -6 }, { "lvl2", 0.8f }, { "hpf", 2 }, { "cutoff", 3500 }, { "envAmt", 0.08f },
            { "e1a", 0.6f }, { "e1s", 0.8f }, { "e2a", 0.45f }, { "e2s", 1 }, { "e2r", 1.4f },
            { "l1shape", 0 }, { "l1rate", 5.2f }, { "l1delay", 1.2f }, { "l1pitch", 0.15f },
            { "analog", 0.6f }, { "chorus", 3 }, { "rvMix", 0.3f }, { "rvTime", 0.6f }, { "volume", -2.5f } } },
        { "Unison-padi", dChords, 60, {
            { "o2fine", 11 }, { "lvl2", 0.6f }, { "cutoff", 5000 }, { "e2a", 0.4f }, { "e2s", 1 }, { "e2r", 1.8f },
            { "unison", 7 }, { "detune", 0.55f }, { "spread", 1 }, { "voices", 8 },
            { "chorus", 1 }, { "dlMix", 0.18f }, { "dlTime", 8 }, { "rvMix", 0.3f }, { "rvTime", 0.75f }, { "volume", -2.5f } } },
        { "Hengittävä PWM", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.05f }, { "o1pwm", 0.85f }, { "o1pwmSrc", 2 },
            { "o2saw", 0 }, { "o2pulse", 1 }, { "o2pwm", 0.7f }, { "o2pwmSrc", 1 }, { "o2fine", 4 }, { "lvl2", 0.7f },
            { "l2rate", 0.25f }, { "cutoff", 3000 }, { "e1a", 2.5f }, { "e1d", 3 }, { "e1s", 0.3f }, { "e1r", 3 },
            { "e2a", 1.2f }, { "e2s", 1 }, { "e2r", 3 }, { "chorus", 1 }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", -6.5f } } },
        { "Pakkasmatto", dChords, 55, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2oct", 1 }, { "o2fine", -8 }, { "lvl2", 0.7f }, { "noise", 0.08f },
            { "ftype", 1 }, { "cutoff", 900 }, { "reso", 0.25f }, { "keyTrack", 0.3f },
            { "l2shape", 0 }, { "l2rate", 0.07f }, { "l2cut", 0.8f },
            { "e2a", 1.8f }, { "e2s", 1 }, { "e2r", 4 }, { "velAmp", 0.1f },
            { "unison", 3 }, { "detune", 0.4f }, { "spread", 1 }, { "analog", 0.6f },
            { "chorus", 2 }, { "rvType", 0 }, { "rvTime", 0.95f }, { "rvMix", 0.45f }, { "volume", 0.5f } } },
        { "Talviyö", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.6f }, { "o2oct", 3 }, { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2pw", 0.6f },
            { "o2pwm", 0.4f }, { "o2pwmSrc", 1 }, { "lvl2", 0.5f },
            { "ftype", 2 }, { "cutoff", 2200 }, { "reso", 0.4f }, { "l2rate", 0.12f }, { "l2cut", 1.2f },
            { "e2a", 1.5f }, { "e2s", 1 }, { "e2r", 3.5f }, { "chorus", 2 },
            { "dlTime", 8 }, { "dlFb", 0.5f }, { "dlMix", 0.25f }, { "rvType", 1 }, { "rvTime", 0.9f }, { "rvMix", 0.4f }, { "volume", 0.5f } } },
        { "Lasipadi", dChords, 64, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.75f }, { "o2oct", 3 }, { "o2saw", 0.6f }, { "o2fine", 3 }, { "lvl2", 0.6f },
            { "hpf", 3 }, { "cutoff", 7000 }, { "reso", 0.35f },
            { "e2a", 0.25f }, { "e2d", 2 }, { "e2s", 0.7f }, { "e2r", 2.5f }, { "chorus", 3 },
            { "rvType", 1 }, { "rvTime", 0.8f }, { "rvMix", 0.35f }, { "volume", 3.5f } } },
        { "Z-plane-kuoro", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", 6 }, { "lvl2", 0.8f }, { "ftype", 8 }, { "cutoff", 900 }, { "reso", 0.6f },
            { "luonne", 0.3f }, { "l2shape", 1 }, { "l2rate", 0.15f }, { "l2cut", 0.8f },
            { "e2a", 0.6f }, { "e2s", 1 }, { "e2r", 2 }, { "unison", 2 }, { "detune", 0.3f }, { "chorus", 2 },
            { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", -1.5f } } },
        { "Kuiskaava padi", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", 9 }, { "lvl2", 0.7f }, { "noise", 0.15f }, { "ftype", 15 }, { "cutoff", 1500 },
            { "reso", 0.5f }, { "luonne", 0.35f }, { "e2a", 1 }, { "e2s", 1 }, { "e2r", 2.5f }, { "unison", 2 },
            { "chorus", 2 }, { "rvMix", 0.35f }, { "rvTime", 0.8f }, { "volume", 4 } } },
        { "Pimeä drone", dNote, 36, {
            { "o1saw", 1 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2pw", 0.7f }, { "o2pwm", 0.3f }, { "o2pwmSrc", 1 }, { "o2semi", 7 },
            { "lvl2", 0.6f }, { "sub", 0.7f }, { "subOct", 1 }, { "noise", 0.1f },
            { "ftype", 7 }, { "cutoff", 500 }, { "reso", 0.55f }, { "keyTrack", 0 }, { "l2shape", 0 }, { "l2rate", 0.05f }, { "l2cut", 1.5f },
            { "e2a", 2.5f }, { "e2s", 1 }, { "e2r", 5 }, { "analog", 0.8f }, { "chorus", 1 },
            { "rvTime", 1 }, { "rvMix", 0.4f }, { "volume", 4.5f } } },
        { "Goa-padi", dChords, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 10 }, { "lvl2", 0.8f }, { "cutoff", 2500 }, { "reso", 0.3f },
            { "e2a", 0.5f }, { "e2s", 1 }, { "e2r", 1.5f }, { "unison", 3 }, { "detune", 0.35f },
            { "phAmt", 0.75f }, { "phRate", 1 }, { "phFb", 0.6f }, { "dlTime", 5 }, { "dlFb", 0.45f }, { "dlMix", 0.25f },
            { "rvMix", 0.25f }, { "volume", 1.5f } } },
        { "Trancegate-padi", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", 8 }, { "lvl2", 0.8f }, { "cutoff", 4000 }, { "e2a", 0.05f }, { "e2s", 1 }, { "e2r", 1 },
            { "l2shape", 4 }, { "l2sync", 7 }, { "l2amp", 1 }, { "unison", 5 }, { "detune", 0.4f }, { "spread", 1 },
            { "dlTime", 3 }, { "dlFb", 0.3f }, { "dlMix", 0.2f }, { "rvMix", 0.25f }, { "volume", -3.5f } } },
        { "SEM-pyyhkäisy", dChords, 60, {
            { "o1saw", 1 }, { "o1pulse", 0.5f }, { "o1pwm", 0.4f }, { "o2fine", -5 }, { "lvl2", 0.8f },
            { "ftype", 2 }, { "cutoff", 400 }, { "reso", 0.5f }, { "envAmt", 0.5f }, { "luonne", 0.25f },
            { "e1a", 2.5f }, { "e1d", 3 }, { "e1s", 0.2f }, { "e1r", 2 }, { "e2a", 0.3f }, { "e2s", 1 }, { "e2r", 2 },
            { "chorus", 1 }, { "rvMix", 0.25f }, { "volume", 4 } } },
        { "Muistojen tausta", dChords, 60, {
            { "o1saw", 0.7f }, { "o1pulse", 0.6f }, { "o1pwm", 0.6f }, { "l1rate", 0.4f }, { "l1retrig", 0 }, { "o2oct", 1 },
            { "lvl2", 0.4f }, { "cutoff", 1800 }, { "e2a", 1.2f }, { "e2s", 1 }, { "e2r", 3 },
            { "l2shape", 0 }, { "l2rate", 0.3f }, { "l2pitch", 0.06f }, { "analog", 0.9f },
            { "chorus", 1 }, { "dlTime", 9 }, { "dlFb", 0.55f }, { "dlMix", 0.25f }, { "rvTime", 0.85f }, { "rvMix", 0.35f }, { "volume", 3.5f } } },

        // ------------------------------------------------------------------ brass
        { "Juno-brass", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", 5 }, { "lvl2", 0.6f }, { "cutoff", 600 }, { "reso", 0.12f }, { "envAmt", 0.42f },
            { "e1a", 0.06f }, { "e1d", 0.7f }, { "e1s", 0.55f }, { "e1r", 0.4f }, { "e2a", 0.03f }, { "e2s", 0.9f }, { "e2r", 0.3f },
            { "velCut", 0.3f }, { "chorus", 1 }, { "rvMix", 0.15f }, { "volume", -2 } } },
        { "Hyppy-brass", dChords, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 9 }, { "lvl2", 0.8f }, { "cutoff", 1000 }, { "envAmt", 0.35f },
            { "e1a", 0.01f }, { "e1d", 0.5f }, { "e1s", 0.6f }, { "e2s", 1 }, { "e2r", 0.25f },
            { "unison", 2 }, { "detune", 0.3f }, { "chorus", 1 }, { "rvMix", 0.15f }, { "rvType", 1 }, { "volume", -5.5f } } },
        { "Paksu brass", dChords, 60, {
            { "o1saw", 1 }, { "o2oct", 1 }, { "lvl2", 0.6f }, { "sub", 0.2f }, { "ftype", 1 }, { "cutoff", 500 }, { "reso", 0.15f },
            { "drive", 0.3f }, { "envAmt", 0.45f }, { "e1a", 0.12f }, { "e1d", 0.9f }, { "e1s", 0.5f },
            { "e2a", 0.05f }, { "e2s", 1 }, { "e2r", 0.35f }, { "unison", 3 }, { "detune", 0.35f }, { "spread", 0.8f },
            { "chorus", 1 }, { "rvMix", 0.2f }, { "volume", -2.5f } } },
        { "Hidas brass", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", -7 }, { "lvl2", 0.8f }, { "cutoff", 350 }, { "reso", 0.2f }, { "envAmt", 0.5f },
            { "e1a", 1.2f }, { "e1d", 1.5f }, { "e1s", 0.6f }, { "e1r", 1 }, { "e2a", 0.4f }, { "e2s", 1 }, { "e2r", 1 },
            { "l1shape", 0 }, { "l1rate", 5 }, { "l1delay", 1.5f }, { "l1pitch", 0.1f }, { "chorus", 2 }, { "rvMix", 0.25f }, { "volume", -2 } } },

        // ------------------------------------------------------------------ koskettimet ja plingit
        { "Juno-kosketin", dChords, 60, {
            { "o1saw", 0.6f }, { "o1pulse", 0.8f }, { "o1pw", 0.4f }, { "cutoff", 900 }, { "envAmt", 0.4f },
            { "e1d", 0.9f }, { "e1s", 0.15f }, { "e1r", 0.5f }, { "e2d", 1.6f }, { "e2s", 0.3f }, { "e2r", 0.5f },
            { "velCut", 0.4f }, { "velAmp", 0.6f }, { "chorus", 1 }, { "rvMix", 0.15f }, { "volume", 2.5f } } },
        { "Sähköpiano", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.55f }, { "o2oct", 3 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2pw", 0.8f },
            { "lvl2", 0.35f }, { "cutoff", 700 }, { "envAmt", 0.35f }, { "keyTrack", 0.8f },
            { "e1d", 1.5f }, { "e1s", 0.1f }, { "e2d", 2.5f }, { "e2s", 0.2f }, { "e2r", 0.6f }, { "velCut", 0.5f }, { "velAmp", 0.7f },
            { "l2shape", 0 }, { "l2rate", 4.5f }, { "l2amp", 0.2f }, { "chorus", 2 }, { "rvMix", 0.15f }, { "volume", -1 } } },
        { "Pluck", dMelody, 60, {
            { "o1saw", 1 }, { "o2fine", 6 }, { "lvl2", 0.7f }, { "cutoff", 400 }, { "reso", 0.3f }, { "envAmt", 0.55f },
            { "e1d", 0.25f }, { "e1s", 0 }, { "e1r", 0.2f }, { "e2d", 0.5f }, { "e2s", 0 }, { "e2r", 0.3f },
            { "velCut", 0.3f }, { "chorus", 1 }, { "dlTime", 5 }, { "dlFb", 0.35f }, { "dlMix", 0.2f }, { "rvMix", 0.15f }, { "volume", 8 } } },
        { "Arpeggio-pluck", dMelody, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.5f }, { "o1pwm", 0.3f }, { "o1pwmSrc", 2 },
            { "cutoff", 600 }, { "reso", 0.45f }, { "envAmt", 0.5f }, { "e1d", 0.18f }, { "e1s", 0 },
            { "e2d", 0.3f }, { "e2s", 0 }, { "e2r", 0.15f }, { "unison", 2 }, { "detune", 0.25f },
            { "dlTime", 3 }, { "dlFb", 0.45f }, { "dlMix", 0.3f }, { "rvMix", 0.12f }, { "volume", 8 } } },
        { "Puupluck", dMelody, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0 }, { "o2oct", 3 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "lvl2", 0.3f },
            { "ftype", 9 }, { "cutoff", 900 }, { "reso", 0.75f }, { "keyTrack", 1 }, { "envAmt", 0.2f }, { "e1d", 0.12f }, { "e1s", 0 },
            { "e2d", 0.35f }, { "e2s", 0 }, { "e2r", 0.3f }, { "rvType", 1 }, { "rvMix", 0.2f }, { "volume", 6 } } },
        { "Klavi", dMelody, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.85f }, { "hpf", 3 }, { "ftype", 1 }, { "cutoff", 1200 }, { "reso", 0.35f },
            { "envAmt", 0.45f }, { "keyTrack", 0.7f }, { "e1d", 0.2f }, { "e1s", 0.1f }, { "e2d", 0.8f }, { "e2s", 0.2f }, { "e2r", 0.15f },
            { "velCut", 0.5f }, { "velAmp", 0.6f }, { "phAmt", 0.4f }, { "phRate", 3 }, { "volume", 7.5f } } },
        { "Cembalo", dChords, 60, {
            { "o1saw", 1 }, { "o2oct", 3 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2pw", 0.6f }, { "lvl2", 0.6f },
            { "hpf", 2 }, { "cutoff", 2500 }, { "envAmt", 0.3f }, { "e1d", 0.6f }, { "e1s", 0 },
            { "e2d", 1.3f }, { "e2s", 0 }, { "e2r", 0.4f }, { "velAmp", 0.2f }, { "rvType", 1 }, { "rvMix", 0.15f }, { "volume", -3 } } },
        { "Urut", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o2oct", 3 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "lvl2", 0.6f },
            { "sub", 0.6f }, { "cutoff", 5000 }, { "keyTrack", 0.5f }, { "e2a", 0.005f }, { "e2s", 1 }, { "e2r", 0.06f },
            { "velAmp", 0 }, { "chorus", 3 }, { "rvMix", 0.2f }, { "volume", -9.5f } } },
        { "Soittorasia", dMelody, 72, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.6f }, { "o2oct", 4 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2semi", 7 },
            { "lvl2", 0.3f }, { "hpf", 3 }, { "cutoff", 6000 }, { "e2d", 1.2f }, { "e2s", 0 }, { "e2r", 1.2f },
            { "chorus", 2 }, { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlMix", 0.25f }, { "rvType", 1 }, { "rvTime", 0.7f }, { "rvMix", 0.35f }, { "volume", 2 } } },
        { "Kellot", dMelody, 72, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.3f }, { "o2saw", 1 }, { "o2semi", 19 }, { "o2fine", 14 }, { "sync", 1 },
            { "lvl1", 0.5f }, { "lvl2", 0.7f }, { "cutoff", 5000 }, { "keyTrack", 0.7f },
            { "e2d", 2.5f }, { "e2s", 0 }, { "e2r", 2.5f }, { "velAmp", 0.6f },
            { "chorus", 1 }, { "rvType", 1 }, { "rvTime", 0.8f }, { "rvMix", 0.35f }, { "volume", -1.5f } } },

        // ------------------------------------------------------------------ liidit
        { "Sync-liidi", dMelody, 60, {
            { "o1saw", 0 }, { "o1pulse", 0 }, { "o2saw", 1 }, { "o2semi", 12 }, { "sync", 1 }, { "lvl1", 0 }, { "lvl2", 1 },
            { "penvAmt", 24 }, { "penvTime", 0.5f }, { "penvDest", 1 }, { "glide", 0.05f }, { "glideMode", 2 },
            { "cutoff", 7000 }, { "e2s", 1 }, { "e2r", 0.2f },
            { "l1shape", 0 }, { "l1rate", 5.5f }, { "l1delay", 0.6f }, { "l1pitch", 0.2f },
            { "vmode", 2 }, { "unison", 2 }, { "detune", 0.2f }, { "dlTime", 5 }, { "dlFb", 0.35f }, { "dlMix", 0.2f }, { "volume", -1 } } },
        { "Sync-kirkuja", dMelody, 60, {
            { "o2saw", 1 }, { "o2pulse", 0.5f }, { "o2semi", 7 }, { "sync", 1 }, { "lvl1", 0.3f }, { "lvl2", 1 },
            { "penvAmt", 12 }, { "penvTime", 1.2f }, { "penvDest", 1 },
            { "ftype", 3 }, { "cutoff", 4000 }, { "reso", 0.45f }, { "drive", 0.4f },
            { "vmode", 1 }, { "glide", 0.04f }, { "distType", 0 }, { "dist", 0.4f }, { "distMix", 0.4f },
            { "dlTime", 3 }, { "dlMix", 0.2f }, { "volume", 6 } } },
        { "Goa-liidi", dMelody, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 12 }, { "lvl2", 0.8f }, { "ftype", 11 }, { "cutoff", 1200 }, { "reso", 0.65f },
            { "drive", 0.3f }, { "envAmt", 0.35f }, { "e1d", 0.3f }, { "e1s", 0.3f }, { "luonne", 0.5f },
            { "vmode", 1 }, { "glide", 0.03f }, { "unison", 3 }, { "detune", 0.3f },
            { "phAmt", 0.6f }, { "phRate", 2 }, { "phFb", 0.6f }, { "dlTime", 5 }, { "dlFb", 0.5f }, { "dlMix", 0.3f }, { "rvMix", 0.15f }, { "volume", 7.5f } } },
        { "Trance-liidi", dMelody, 72, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2oct", 3 }, { "lvl2", 0.4f }, { "cutoff", 6000 }, { "envAmt", 0.15f },
            { "e2a", 0.005f }, { "e2s", 1 }, { "e2r", 0.3f },
            { "vmode", 0 }, { "unison", 7 }, { "detune", 0.5f }, { "spread", 1 },
            { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlMix", 0.25f }, { "rvTime", 0.7f }, { "rvMix", 0.25f }, { "volume", -1 } } },
        { "PWM-liidi", dMelody, 60, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pwm", 0.6f }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2fine", -10 },
            { "o2pwm", 0.6f }, { "o2pwmSrc", 1 }, { "lvl2", 0.8f }, { "l2rate", 3.3f },
            { "cutoff", 2500 }, { "reso", 0.2f }, { "envAmt", 0.2f }, { "e1d", 0.4f }, { "e1s", 0.5f },
            { "l1shape", 0 }, { "l1rate", 5.8f }, { "l1delay", 0.5f }, { "l1pitch", 0.2f },
            { "vmode", 2 }, { "glide", 0.06f }, { "glideMode", 2 }, { "chorus", 1 }, { "dlMix", 0.15f }, { "volume", -2.5f } } },
        { "Chip-liidi", dMelody, 72, {
            { "alias", 1 }, { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.75f }, { "cutoff", 20000 }, { "keyTrack", 0 },
            { "e2a", 0.001f }, { "e2d", 0.15f }, { "e2s", 0.7f }, { "e2r", 0.05f }, { "velAmp", 0 },
            { "l1shape", 1 }, { "l1rate", 6.5f }, { "l1delay", 0.3f }, { "l1pitch", 0.35f }, { "glideMode", 0 },
            { "vmode", 1 }, { "analog", 0 }, { "volume", -3.5f } } },
        { "Chip-kantti", dMelody, 72, {
            { "alias", 1 }, { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0 }, { "cutoff", 20000 }, { "keyTrack", 0 },
            { "e2a", 0.001f }, { "e2d", 0.25f }, { "e2s", 0.5f }, { "e2r", 0.04f }, { "velAmp", 0 },
            { "glideMode", 0 }, { "vmode", 1 }, { "analog", 0 }, { "dlTime", 1 }, { "dlFb", 0.3f }, { "dlMix", 0.2f }, { "dlMode", 0 }, { "volume", -4 } } },
        { "Huilu", dMelody, 72, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.15f }, { "noise", 0.12f }, { "ftype", 1 }, { "cutoff", 1400 },
            { "keyTrack", 0.8f }, { "e2a", 0.08f }, { "e2s", 1 }, { "e2r", 0.2f },
            { "l1shape", 0 }, { "l1rate", 5 }, { "l1delay", 0.5f }, { "l1pitch", 0.12f }, { "l2shape", 0 }, { "l2rate", 4.5f },
            { "l2amp", 0.12f }, { "vmode", 2 }, { "glide", 0.03f }, { "glideMode", 2 }, { "rvMix", 0.2f }, { "volume", -5 } } },
        { "Moog-liidi", dMelody, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 8 }, { "lvl2", 1 }, { "o2oct", 1 }, { "ftype", 1 }, { "cutoff", 1500 },
            { "reso", 0.35f }, { "drive", 0.5f }, { "envAmt", 0.3f }, { "e1d", 0.5f }, { "e1s", 0.4f },
            { "vmode", 2 }, { "glide", 0.08f }, { "glideMode", 2 }, { "dlMix", 0.15f }, { "dlTime", 8 }, { "volume", 0.5f } } },
        { "MS-20-kirkuja", dMelody, 60, {
            { "o1saw", 1 }, { "o2pulse", 1 }, { "o2saw", 0 }, { "o2fine", 5 }, { "lvl2", 0.7f }, { "ftype", 3 }, { "cutoff", 800 },
            { "reso", 0.75f }, { "drive", 0.5f }, { "envAmt", 0.45f }, { "e1d", 0.35f }, { "e1s", 0.25f },
            { "vmode", 1 }, { "glide", 0.03f }, { "dlTime", 3 }, { "dlMix", 0.15f }, { "volume", -0.5f } } },
        { "Polivoks-ärjy", dMelody, 48, {
            { "o1saw", 1 }, { "o2pulse", 1 }, { "o2saw", 0 }, { "o2oct", 1 }, { "lvl2", 0.8f }, { "ftype", 4 }, { "cutoff", 700 },
            { "reso", 0.85f }, { "drive", 0.7f }, { "envAmt", 0.5f }, { "e1d", 0.4f }, { "e1s", 0.2f },
            { "vmode", 1 }, { "distType", 6 }, { "dist", 0.5f }, { "distMix", 0.35f }, { "volume", -1 } } },
        { "Steiner-kirkuna", dMelody, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 15 }, { "lvl2", 0.8f }, { "ftype", 6 }, { "cutoff", 600 }, { "reso", 0.8f },
            { "drive", 0.4f }, { "envAmt", 0.55f }, { "e1d", 0.6f }, { "e1s", 0.3f }, { "l1shape", 5 }, { "l1sync", 7 },
            { "l1retrig", 0 }, { "l1cut", 0.6f }, { "vmode", 1 }, { "dlTime", 5 }, { "dlMix", 0.2f }, { "volume", -1 } } },
        { "Särö-liidi", dMelody, 60, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 10 }, { "lvl2", 1 }, { "cutoff", 3000 }, { "reso", 0.2f },
            { "vmode", 2 }, { "glide", 0.05f }, { "glideMode", 2 }, { "bend", 12 },
            { "l1shape", 0 }, { "l1rate", 5.5f }, { "l1delay", 0.8f }, { "l1pitch", 0.25f },
            { "distType", 6 }, { "dist", 0.65f }, { "distTone", 0.45f }, { "distMix", 1 },
            { "dlTime", 8 }, { "dlFb", 0.3f }, { "dlMix", 0.2f }, { "rvMix", 0.15f }, { "volume", 4 } } },

        // ------------------------------------------------------------------ bassot
        { "Juno-basso", dBass, 36, {
            { "o1saw", 1 }, { "sub", 0.8f }, { "cutoff", 300 }, { "reso", 0.2f }, { "envAmt", 0.4f },
            { "e1d", 0.25f }, { "e1s", 0.1f }, { "e2d", 0.6f }, { "e2s", 0.6f }, { "e2r", 0.08f }, { "keyTrack", 0.3f }, { "volume", -3 } } },
        { "Sub-basso", dBass, 36, {
            { "o1saw", 0 }, { "o1pulse", 0.5f }, { "sub", 1 }, { "ftype", 1 }, { "cutoff", 250 }, { "keyTrack", 0.3f },
            { "e2s", 1 }, { "e2r", 0.08f }, { "vmode", 2 }, { "glide", 0.03f }, { "glideMode", 2 }, { "analog", 0.2f }, { "volume", -7 } } },
        { "Pulssibasso", dBass, 36, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.3f }, { "o1pwm", 0.5f }, { "o1pwmSrc", 2 }, { "sub", 0.6f },
            { "cutoff", 400 }, { "reso", 0.25f }, { "envAmt", 0.35f }, { "e1d", 0.2f }, { "e1s", 0 },
            { "e2d", 0.4f }, { "e2s", 0.5f }, { "e2r", 0.06f }, { "volume", -2 } } },
        { "Moog-basso", dBass, 36, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2oct", 1 }, { "o2fine", 6 }, { "lvl2", 0.8f }, { "ftype", 1 }, { "cutoff", 250 },
            { "reso", 0.3f }, { "drive", 0.4f }, { "envAmt", 0.4f }, { "e1d", 0.3f }, { "e1s", 0.15f }, { "e2s", 1 }, { "e2r", 0.06f },
            { "vmode", 2 }, { "glide", 0.05f }, { "glideMode", 2 } } },
        { "Goa-rulla", dBass, 36, {
            { "o1saw", 1 }, { "ftype", 11 }, { "cutoff", 220 }, { "reso", 0.45f }, { "drive", 0.25f }, { "luonne", 0.3f },
            { "envAmt", 0.45f }, { "e1d", 0.14f }, { "e1s", 0 }, { "e2d", 0.18f }, { "e2s", 0 }, { "e2r", 0.05f },
            { "keyTrack", 0.2f }, { "vmode", 1 }, { "glideMode", 0 }, { "analog", 0.15f }, { "volume", 7 } } },
        { "Acid-basso", dBass, 36, {
            { "o1saw", 1 }, { "ftype", 10 }, { "cutoff", 300 }, { "reso", 0.8f }, { "envAmt", 0.5f }, { "e1d", 0.3f }, { "e1s", 0 },
            { "e2s", 1 }, { "e2r", 0.05f }, { "keyTrack", 0.2f }, { "velCut", 0.5f },
            { "vmode", 2 }, { "glide", 0.05f }, { "glideMode", 2 }, { "distType", 0 }, { "dist", 0.5f }, { "distMix", 0.4f }, { "volume", 7 } } },
        { "Reese", dBass, 36, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 16 }, { "lvl2", 1 }, { "sub", 0.4f }, { "ftype", 1 }, { "cutoff", 700 },
            { "reso", 0.1f }, { "keyTrack", 0.3f }, { "e2s", 1 }, { "e2r", 0.15f }, { "vmode", 2 }, { "glide", 0.04f },
            { "glideMode", 2 }, { "unison", 2 }, { "detune", 0.35f }, { "spread", 0.3f }, { "volume", -4 } } },
        { "Synkkä Reese", dBass, 36, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", -21 }, { "lvl2", 1 }, { "sub", 0.5f }, { "ftype", 4 }, { "cutoff", 500 },
            { "reso", 0.35f }, { "drive", 0.5f }, { "l2shape", 1 }, { "l2sync", 4 }, { "l2cut", 1 },
            { "e2s", 1 }, { "e2r", 0.15f }, { "vmode", 2 }, { "unison", 3 }, { "detune", 0.4f },
            { "distType", 2 }, { "dist", 0.5f }, { "distMix", 0.5f }, { "volume", 1 } } },
        { "Sync-basso", dBass, 36, {
            { "o2saw", 1 }, { "o2semi", 12 }, { "sync", 1 }, { "lvl1", 0.5f }, { "lvl2", 1 }, { "sub", 0.6f },
            { "penvAmt", 19 }, { "penvTime", 0.25f }, { "penvDest", 1 }, { "ftype", 1 }, { "cutoff", 1200 }, { "envAmt", 0.2f },
            { "e1d", 0.2f }, { "e1s", 0.2f }, { "e2s", 1 }, { "e2r", 0.06f }, { "vmode", 1 }, { "volume", -6 } } },

        // ------------------------------------------------------------------ efektit
        { "Tuuli", dNote, 60, {
            { "o1saw", 0 }, { "lvl1", 0 }, { "noise", 1 }, { "ftype", 13 }, { "cutoff", 900 }, { "reso", 0.7f }, { "keyTrack", 0 },
            { "l2shape", 0 }, { "l2rate", 0.13f }, { "l2cut", 1.6f }, { "l1shape", 5 }, { "l1rate", 1.3f }, { "l1cut", 0.4f },
            { "l1retrig", 0 }, { "e2a", 1.5f }, { "e2s", 1 }, { "e2r", 3 }, { "rvTime", 0.8f }, { "rvMix", 0.4f }, { "volume", 8 } } },
        { "Laser", dMelody, 72, {
            { "o1saw", 0 }, { "o1pulse", 1 }, { "o1pw", 0.4f }, { "penvAmt", 48 }, { "penvTime", 0.18f }, { "cutoff", 6000 },
            { "reso", 0.4f }, { "e2d", 0.25f }, { "e2s", 0 }, { "e2r", 0.15f }, { "dlTime", 1 }, { "dlFb", 0.45f }, { "dlMix", 0.3f }, { "volume", 8 } } },
        { "Sireeni", dNote, 67, {
            { "o1saw", 0.6f }, { "o1pulse", 1 }, { "l1shape", 1 }, { "l1rate", 0.6f }, { "l1pitch", 7 },
            { "cutoff", 4000 }, { "e2s", 1 }, { "e2r", 0.5f }, { "vmode", 1 }, { "chorus", 3 }, { "rvMix", 0.3f }, { "volume", -2 } } },
        { "Avaruusradio", dNote, 48, {
            { "o1saw", 1 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2fine", 8 }, { "lvl2", 0.7f }, { "noise", 0.05f },
            { "ftype", 15 }, { "cutoff", 1200 }, { "reso", 0.7f }, { "drive", 0.6f }, { "luonne", 0.85f },
            { "e2a", 0.05f }, { "e2s", 1 }, { "e2r", 1 }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", 8 } } },
        { "Robottikuoro", dChords, 60, {
            { "o1saw", 1 }, { "o2fine", 7 }, { "lvl2", 0.8f }, { "ftype", 15 }, { "cutoff", 600 }, { "reso", 0.8f },
            { "luonne", 0.2f }, { "l2shape", 5 }, { "l2sync", 6 }, { "l2cut", 2 }, { "e2a", 0.1f }, { "e2s", 1 }, { "e2r", 1 },
            { "unison", 3 }, { "detune", 0.25f }, { "chorus", 2 }, { "rvMix", 0.25f }, { "volume", 2.5f } } },
        { "S&H-robotti", dNote, 48, {
            { "o1saw", 1 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2oct", 3 }, { "lvl2", 0.5f }, { "cutoff", 700 }, { "reso", 0.75f },
            { "l1shape", 5 }, { "l1sync", 7 }, { "l1retrig", 0 }, { "l1cut", 2.2f }, { "e2s", 1 }, { "e2r", 0.6f },
            { "dlTime", 5 }, { "dlFb", 0.45f }, { "dlMix", 0.3f }, { "volume", 1 } } },
        { "Nousu", dNote, 48, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 12 }, { "lvl2", 1 }, { "noise", 0.4f }, { "penvAmt", -24 }, { "penvTime", 5 },
            { "cutoff", 300 }, { "reso", 0.45f }, { "envAmt", 0.75f }, { "e1a", 4 }, { "e1s", 1 },
            { "e2a", 3 }, { "e2s", 1 }, { "e2r", 1 }, { "unison", 5 }, { "detune", 0.5f }, { "spread", 1 },
            { "phAmt", 0.6f }, { "phRate", 4 }, { "rvMix", 0.3f }, { "volume", 6 } } },
        { "Kosmos-pulssi", dNote, 36, {
            { "o1saw", 1 }, { "sub", 0.6f }, { "ftype", 7 }, { "cutoff", 300 }, { "reso", 0.7f }, { "envAmt", 0.4f },
            { "e1d", 0.12f }, { "e1s", 0 }, { "l2shape", 4 }, { "l2sync", 7 }, { "l2amp", 1 },
            { "l1shape", 0 }, { "l1sync", 3 }, { "l1retrig", 0 }, { "l1cut", 1.5f },
            { "e2s", 1 }, { "e2r", 0.5f }, { "dlTime", 5 }, { "dlFb", 0.5f }, { "dlMix", 0.3f }, { "rvMix", 0.2f }, { "volume", 8 } } },
        // ------------------------------------------------------------------ supersahat (JP-8000-henkiset)
        { "JP-supersaha", dChords, 60, {
            { "o1super", 1 }, { "alias", 1 }, { "ssDet", 0.55f }, { "ssMix", 0.7f }, { "cutoff", 9000 }, { "keyTrack", 0.3f },
            { "e2a", 0.01f }, { "e2s", 1 }, { "e2r", 0.6f }, { "chorus", 1 }, { "rvTime", 0.6f }, { "rvMix", 0.2f }, { "volume", -4 } } },
        { "Supersaha-liidi", dMelody, 72, {
            { "o1super", 1 }, { "ssDet", 0.5f }, { "ssMix", 0.65f }, { "o2super", 1 }, { "o2oct", 3 }, { "lvl2", 0.35f },
            { "cutoff", 7000 }, { "e2a", 0.003f }, { "e2s", 1 }, { "e2r", 0.35f },
            { "l1shape", 0 }, { "l1rate", 5.5f }, { "l1delay", 0.7f }, { "l1pitch", 0.15f },
            { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlMix", 0.25f }, { "rvTime", 0.7f }, { "rvMix", 0.25f }, { "volume", -1.5f } } },
        { "JP-padi", dChords, 60, {
            { "o1super", 1 }, { "ssDet", 0.4f }, { "ssMix", 0.8f }, { "o2super", 1 }, { "o2oct", 1 }, { "lvl2", 0.5f },
            { "cutoff", 2800 }, { "reso", 0.1f }, { "e2a", 0.9f }, { "e2s", 1 }, { "e2r", 2.5f },
            { "l2shape", 0 }, { "l2rate", 0.1f }, { "l2cut", 0.6f }, { "chorus", 2 }, { "rvTime", 0.85f }, { "rvMix", 0.35f }, { "volume", -2 } } },
        { "Supersaha-pluck", dMelody, 60, {
            { "o1super", 1 }, { "ssDet", 0.45f }, { "ssMix", 0.7f }, { "cutoff", 700 }, { "reso", 0.25f }, { "envAmt", 0.5f },
            { "e1d", 0.3f }, { "e1s", 0 }, { "e2d", 0.6f }, { "e2s", 0 }, { "e2r", 0.35f }, { "velCut", 0.3f },
            { "dlTime", 5 }, { "dlFb", 0.45f }, { "dlMix", 0.3f }, { "rvMix", 0.2f }, { "volume", 8.5f } } },
        { "Supersaha-hoover", dHoover, 48, {
            { "o1super", 1 }, { "ssDet", 0.75f }, { "ssMix", 0.9f },
            { "o2saw", 0 }, { "o2pwsaw", 1 }, { "o2oct", 1 }, { "o2pwm", 0.6f }, { "o2pwmSrc", 1 }, { "lvl2", 0.8f }, { "sub", 0.3f },
            { "glide", 0.15f }, { "penvAmt", -12 }, { "penvTime", 0.4f }, { "bend", 12 }, { "l2rate", 0.8f },
            { "cutoff", 4500 }, { "e2s", 1 }, { "e2r", 0.3f }, { "vmode", 2 }, { "unison", 2 }, { "detune", 0.3f },
            { "chorus", 3 }, { "rvMix", 0.18f }, { "volume", -2.5f } } },
        { "Euro-trance-sointu", dChords, 60, {
            { "o1super", 1 }, { "alias", 1 }, { "ssDet", 0.6f }, { "ssMix", 0.75f }, { "o2super", 1 }, { "o2oct", 3 }, { "lvl2", 0.4f },
            { "cutoff", 1200 }, { "reso", 0.2f }, { "envAmt", 0.35f }, { "e1d", 0.25f }, { "e1s", 0.1f },
            { "e2d", 0.3f }, { "e2s", 0.2f }, { "e2r", 0.2f }, { "l2shape", 4 }, { "l2sync", 7 }, { "l2amp", 0.6f },
            { "dlTime", 5 }, { "dlFb", 0.35f }, { "dlMix", 0.25f }, { "rvMix", 0.25f }, { "volume", 6.5f } } },
    };
    return p;
}
} // namespace jp
