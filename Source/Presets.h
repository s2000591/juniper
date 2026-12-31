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
#include <string_view>
#include <algorithm>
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
    std::vector<std::pair<const char*, float>> morphB {};   // v0.8: MORPH-tilan B poikkeamat presetin arvoista (tyhjä = ei B:tä)
    std::vector<std::pair<const char*, float>> second {};
    int sourceA = -1, sourceB = 0;
};

inline const std::vector<Preset>& presets()
{
    static const std::vector<Preset> p = [] {
    std::vector<Preset> bank {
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
            { "drive", 0.4f }, { "envAmt", 0.55f }, { "e1d", 0.6f }, { "e1s", 0.3f }, { "l2shape", 5 }, { "l2sync", 7 },
            { "l2retrig", 0 }, { "l2cut", 0.6f }, { "vmode", 1 }, { "dlTime", 5 }, { "dlMix", 0.2f }, { "volume", -1 } } },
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
            { "l2shape", 0 }, { "l2rate", 0.13f }, { "l2cut", 1.6f }, { "l1shape", 5 }, { "l1rate", 1.3f },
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
            { "l2shape", 5 }, { "l2sync", 7 }, { "l2retrig", 0 }, { "l2cut", 2.2f }, { "e2s", 1 }, { "e2r", 0.6f },
            { "dlTime", 5 }, { "dlFb", 0.45f }, { "dlMix", 0.3f }, { "volume", 1 } } },
        { "Nousu", dNote, 48, {
            { "o1saw", 1 }, { "o2saw", 1 }, { "o2fine", 12 }, { "lvl2", 1 }, { "noise", 0.4f }, { "penvAmt", -24 }, { "penvTime", 5 },
            { "cutoff", 300 }, { "reso", 0.45f }, { "envAmt", 0.75f }, { "e1a", 4 }, { "e1s", 1 },
            { "e2a", 3 }, { "e2s", 1 }, { "e2r", 1 }, { "unison", 5 }, { "detune", 0.5f }, { "spread", 1 },
            { "phAmt", 0.6f }, { "phRate", 4 }, { "rvMix", 0.3f }, { "volume", 6 } } },
        { "Kosmos-pulssi", dNote, 36, {
            { "o1saw", 1 }, { "sub", 0.6f }, { "ftype", 7 }, { "cutoff", 300 }, { "reso", 0.7f }, { "envAmt", 0.4f },
            { "e1d", 0.12f }, { "e1s", 0 }, { "l1retrig", 0 }, { "l1shape", 4 }, { "l1sync", 7 }, { "l1amp", 1 },
            { "l2shape", 0 }, { "l2sync", 3 }, { "l2retrig", 0 }, { "l2cut", 1.5f },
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
        // Old School Euphoria -näytteisiin sovitetut (tools/match.cpp), 2026-12
        { "Rave-molli", dChords, 57, { { "o1saw", 0.6161f }, { "o1pulse", 0.3811f }, { "o1pw", 0.5399f }, { "o1pwm", 0.5229f }, { "o2saw", 0.9348f }, { "o2pulse", 0.7366f }, { "o2fine", 45.91f }, { "o1super", 1 }, { "ssDet", 0.5697f }, { "ssMix", 0.8346f }, { "lvl2", 0.6882f }, { "noise", 0.184f }, { "l1rate", 23.63f }, { "l1amp", 0.005685f }, { "hpf", 2 }, { "ftype", 3 }, { "cutoff", 19600 }, { "reso", 0.2543f }, { "envAmt", 1 }, { "keyTrack", 0.4808f }, { "e1a", 0.03272f }, { "e1d", 0.1109f }, { "e1s", 0.8644f }, { "e1r", 0.008409f }, { "e2a", 0.001063f }, { "e2d", 1.698f }, { "e2s", 0 }, { "e2r", 0.8734f }, { "unison", 4 }, { "detune", 0.05245f }, { "spread", 0.8832f }, { "chorus", 2 }, { "phAmt", 0.02595f }, { "rvTime", 0.5796f }, { "rvMix", 0.2926f }, { "volume", 4.5f } } },
        { "Kvinttistab", dChords, 57, { { "o1saw", 0.3894f }, { "o1pw", 0.4294f }, { "o1pwm", 0.2892f }, { "o2saw", 0.8379f }, { "o2pulse", 0.6199f }, { "o2semi", 7 }, { "o2fine", 36.75f }, { "ssDet", 0.5958f }, { "ssMix", 0.944f }, { "lvl2", 0.7588f }, { "noise", 0.8052f }, { "l1rate", 21.82f }, { "l1amp", 0.09014f }, { "hpf", 3 }, { "ftype", 8 }, { "cutoff", 392 }, { "reso", 0.1086f }, { "envAmt", 0.09225f }, { "keyTrack", 0.4459f }, { "e1a", 0.1055f }, { "e1d", 0.007458f }, { "e1s", 0.7239f }, { "e1r", 0.003746f }, { "e2a", 0.08746f }, { "e2d", 1.358f }, { "e2s", 0 }, { "e2r", 0.416f }, { "unison", 7 }, { "detune", 0.9593f }, { "spread", 0.941f }, { "chorus", 3 }, { "rvTime", 0.4776f }, { "rvMix", 0.3808f }, { "volume", 9.5f }, { "rvWidth", 0.7722f } } },
        { "Tumma stab", dChords, 69, { { "o1saw", 0.8914f }, { "o1pulse", 0.3698f }, { "o1pw", 0.2699f }, { "o1pwm", 0.6727f }, { "o2pulse", 0.6149f }, { "o2fine", -26.51f }, { "ssDet", 0.818f }, { "ssMix", 0.4088f }, { "lvl2", 0.8778f }, { "noise", 0.772f }, { "l1rate", 1.5f }, { "l1amp", 0.6639f }, { "ftype", 6 }, { "cutoff", 2515 }, { "reso", 0.6307f }, { "envAmt", 1 }, { "keyTrack", 0.09853f }, { "e1a", 0.06099f }, { "e1d", 0.01253f }, { "e1s", 0 }, { "e1r", 0.002f }, { "e2a", 0.001f }, { "e2d", 1.225f }, { "e2s", 0 }, { "e2r", 5.453f }, { "unison", 4 }, { "detune", 0.9327f }, { "spread", 0.6094f }, { "chorus", 1 }, { "phAmt", 0.1092f }, { "rvType", 4 }, { "rvTime", 0.5694f }, { "rvMix", 0.01533f }, { "volume", 6.5f }, { "rvWidth", 0.1057f } } },
        { "Staccato-stab", dChords, 69, { { "o1pulse", 0.8095f }, { "o1pw", 0.06929f }, { "o1pwm", 0.4978f }, { "o2saw", 0.7123f }, { "o2pulse", 0.02741f }, { "o2fine", 42.73f }, { "ssDet", 0.7058f }, { "ssMix", 0.1281f }, { "lvl2", 0.4086f }, { "noise", 0.3694f }, { "l1rate", 7.58f }, { "l1amp", 0.1521f }, { "ftype", 5 }, { "cutoff", 20000 }, { "reso", 0.628f }, { "envAmt", 0.9161f }, { "keyTrack", 0.4088f }, { "e1a", 1.241f }, { "e1d", 0.003025f }, { "e1s", 0.2702f }, { "e1r", 0.01103f }, { "e2a", 0.008487f }, { "e2d", 1.687f }, { "e2s", 0 }, { "e2r", 1.856f }, { "unison", 2 }, { "detune", 0.4865f }, { "spread", 0.7294f }, { "chorus", 3 }, { "rvTime", 0.4244f }, { "rvMix", 0.463f }, { "volume", 5 }, { "rvWidth", 0.7635f } } },
        { "Ankara sointu", dChords, 67, { { "o1saw", 0.7732f }, { "o1pulse", 0.8058f }, { "o1pw", 0.2036f }, { "o1pwm", 1 }, { "o2saw", 0.9299f }, { "o2pulse", 0.4672f }, { "o2fine", 11.36f }, { "ssDet", 0.7743f }, { "ssMix", 0.9615f }, { "lvl2", 0.9596f }, { "noise", 0.02867f }, { "l1rate", 26.27f }, { "l1amp", 0.7073f }, { "hpf", 3 }, { "ftype", 11 }, { "cutoff", 2653 }, { "reso", 0.03469f }, { "envAmt", 0.9371f }, { "keyTrack", 0.01903f }, { "e1a", 0.003602f }, { "e1d", 0.002f }, { "e1s", 0.9245f }, { "e1r", 0.03888f }, { "e2a", 0.00262f }, { "e2d", 4.771f }, { "e2s", 0 }, { "e2r", 8.355f }, { "unison", 3 }, { "detune", 0.02944f }, { "spread", 0.5624f }, { "chorus", 1 }, { "phAmt", 0.1922f }, { "rvType", 3 }, { "rvTime", 0.8696f }, { "rvMix", 0.4037f }, { "volume", 4.5f }, { "rvWidth", 0.7762f } } },
        { "Kaukainen tähti", dChords, 69, { { "o1pulse", 0.03132f }, { "o1pwm", 0.5926f }, { "o2saw", 0.9583f }, { "o2pulse", 0.3722f }, { "o2fine", 28.08f }, { "ssDet", 0.275f }, { "ssMix", 0.3873f }, { "lvl2", 0.03816f }, { "noise", 0.1601f }, { "l1rate", 30 }, { "l1amp", 0.117f }, { "ftype", 7 }, { "cutoff", 5960 }, { "reso", 0.1924f }, { "envAmt", 1 }, { "keyTrack", 1 }, { "e1a", 0.01426f }, { "e1d", 1.033f }, { "e1s", 0.7928f }, { "e1r", 0.03984f }, { "e2a", 0.01344f }, { "e2d", 1.884f }, { "e2s", 0 }, { "e2r", 4.851f }, { "unison", 6 }, { "detune", 1 }, { "spread", 0.9284f }, { "chorus", 3 }, { "rvType", 1 }, { "rvTime", 0.6733f }, { "rvMix", 0.09724f }, { "volume", -3 } } },
        { "Trance-poly", dChords, 64, { { "o1pulse", 0.1492f }, { "o1pw", 0.004041f }, { "o2saw", 0.9823f }, { "o2pulse", 1 }, { "o2fine", -31.17f }, { "ssDet", 0.8464f }, { "ssMix", 1 }, { "lvl2", 1 }, { "l1rate", 30 }, { "l1amp", 0.2409f }, { "hpf", 0 }, { "cutoff", 20000 }, { "envAmt", 0.9108f }, { "keyTrack", 0 }, { "e1a", 6.942f }, { "e1d", 15 }, { "e1s", 0.8468f }, { "e1r", 8.492f }, { "e2a", 0.007621f }, { "e2d", 3.475f }, { "e2s", 0 }, { "e2r", 2.643f }, { "unison", 2 }, { "detune", 0.8041f }, { "spread", 1 }, { "chorus", 2 }, { "rvType", 3 }, { "rvTime", 0.3516f }, { "rvMix", 0.07142f }, { "volume", -9 } } },
        { "Korkeat jouset", dNote, 69, { { "o1saw", 0.5994f }, { "o1pw", 0.2408f }, { "o1pwm", 0.175f }, { "o2saw", 0.8765f }, { "o2pulse", 0.0006777f }, { "o2fine", -47.14f }, { "ssDet", 0.9424f }, { "ssMix", 0.3382f }, { "lvl2", 0.3956f }, { "l1rate", 24.46f }, { "l1amp", 0.2084f }, { "hpf", 0 }, { "ftype", 13 }, { "cutoff", 4866 }, { "reso", 0.07318f }, { "envAmt", 0.4028f }, { "keyTrack", 0.007116f }, { "e1a", 0.008229f }, { "e1d", 0.4986f }, { "e1s", 0.1922f }, { "e1r", 0.138f }, { "e2a", 10 }, { "e2d", 0.005616f }, { "e2s", 0.2282f }, { "e2r", 5.948f }, { "unison", 6 }, { "detune", 0.8941f }, { "spread", 0.6727f }, { "chorus", 2 }, { "phAmt", 0.6387f }, { "rvTime", 0.3193f }, { "rvMix", 0.8094f }, { "volume", 12 }, { "rvWidth", 0.9782f } } },
        { "Kuohujouset", dChords, 67, { { "o1pulse", 0.6734f }, { "o1pw", 0.05441f }, { "o1pwm", 0.4862f }, { "o2saw", 0.6547f }, { "o2fine", 5.159f }, { "ssDet", 0.6371f }, { "alias", 1 }, { "ssMix", 0.7426f }, { "lvl2", 0.9663f }, { "noise", 0.7051f }, { "l1rate", 3.11f }, { "l1amp", 0.3885f }, { "hpf", 3 }, { "ftype", 12 }, { "cutoff", 300.2f }, { "reso", 0.02401f }, { "envAmt", 0.6967f }, { "keyTrack", 0.9857f }, { "e1a", 0.001f }, { "e1d", 0.1806f }, { "e1s", 0.6336f }, { "e1r", 0.06922f }, { "e2a", 0.003153f }, { "e2d", 2.486f }, { "e2s", 0.2105f }, { "e2r", 15 }, { "unison", 5 }, { "detune", 0.7198f }, { "spread", 0.8888f }, { "chorus", 3 }, { "phAmt", 0.6186f }, { "rvType", 1 }, { "rvTime", 0.6942f }, { "rvMix", 0.1268f }, { "volume", 7.5f }, { "rvWidth", 0.6293f } } },
        { "Pörröjouset", dChords, 55, { { "o1saw", 0.02136f }, { "o1pulse", 0.882f }, { "o1pw", 0.001944f }, { "o1pwm", 0.9347f }, { "o2saw", 0.5985f }, { "o2pulse", 0.7363f }, { "o2fine", 49.56f }, { "ssDet", 0.6309f }, { "ssMix", 0.7816f }, { "lvl2", 0.7551f }, { "noise", 0.1303f }, { "l1rate", 29.38f }, { "l1amp", 0.8475f }, { "hpf", 2 }, { "ftype", 6 }, { "cutoff", 12090 }, { "reso", 0.07891f }, { "envAmt", -0.2247f }, { "keyTrack", 0.6516f }, { "e1a", 0.001f }, { "e1d", 0.1011f }, { "e1s", 0.6463f }, { "e1r", 0.005239f }, { "e2a", 0.09718f }, { "e2d", 0.002f }, { "e2s", 0.8412f }, { "e2r", 0.29f }, { "unison", 2 }, { "detune", 0.5712f }, { "spread", 1 }, { "chorus", 3 }, { "phAmt", 0.08047f }, { "rvTime", 0.8238f }, { "rvMix", 0.3155f }, { "volume", -0.5f }, { "rvWidth", 0.9421f } } },
        { "Faasijouset", dChords, 69, { { "o1saw", 0.01014f }, { "o1pulse", 0.3099f }, { "o1pwm", 0.0189f }, { "o2saw", 0.9833f }, { "o2pulse", 0.4605f }, { "o2fine", -26.58f }, { "ssDet", 0.506f }, { "ssMix", 0.8479f }, { "lvl2", 0.4302f }, { "noise", 0.004176f }, { "l1rate", 0.4154f }, { "l1amp", 0.1363f }, { "ftype", 3 }, { "cutoff", 1064 }, { "reso", 0.02808f }, { "envAmt", 0.8118f }, { "keyTrack", 0.9426f }, { "e1a", 0.04004f }, { "e1d", 1.907f }, { "e1s", 0.4309f }, { "e1r", 0.01821f }, { "e2a", 0.001222f }, { "e2d", 0.002206f }, { "e2s", 0.7017f }, { "e2r", 2.131f }, { "unison", 2 }, { "detune", 0.5344f }, { "spread", 0.9665f }, { "chorus", 3 }, { "phAmt", 0.3341f }, { "phRate", 4 }, { "rvTime", 0.04118f }, { "rvMix", 0.2517f }, { "volume", 3.5f } } },
        { "Pehmeä matto", dChords, 64, { { "o1saw", 0.7149f }, { "o1pulse", 0.442f }, { "o1pwm", 0.3337f }, { "o2saw", 0.7296f }, { "o2pulse", 0.03249f }, { "o2fine", 1.997f }, { "o1super", 1 }, { "ssDet", 0.3826f }, { "ssMix", 1 }, { "lvl2", 0.3489f }, { "noise", 1 }, { "l1rate", 7.156f }, { "l1amp", 0.02569f }, { "hpf", 0 }, { "ftype", 2 }, { "cutoff", 417.1f }, { "reso", 0.1025f }, { "envAmt", 0.524f }, { "keyTrack", 0.4519f }, { "e1a", 0.001928f }, { "e1d", 7.189f }, { "e1s", 0.4605f }, { "e1r", 0.003021f }, { "e2a", 0.007212f }, { "e2d", 0.01855f }, { "e2s", 0.6647f }, { "e2r", 2.614f }, { "unison", 2 }, { "detune", 0.9188f }, { "spread", 0.969f }, { "chorus", 3 }, { "phAmt", 0.08639f }, { "rvTime", 0.8689f }, { "rvMix", 0.6593f }, { "volume", -6 }, { "rvWidth", 0.9646f } } },
        { "Rave-molli (yksi kosketin)", dMelody, 57, { { "o1saw", 0.6161f }, { "o1pulse", 0.3811f }, { "o1pw", 0.5399f }, { "o1pwm", 0.5229f }, { "o2saw", 0.9348f }, { "o2pulse", 0.7366f }, { "o2fine", 45.91f }, { "o1super", 1 }, { "ssDet", 0.5697f }, { "ssMix", 0.8346f }, { "lvl2", 0.6882f }, { "noise", 0.184f }, { "l1rate", 23.63f }, { "l1amp", 0.005685f }, { "hpf", 2 }, { "ftype", 3 }, { "cutoff", 19600 }, { "reso", 0.2543f }, { "envAmt", 1 }, { "keyTrack", 0.4808f }, { "e1a", 0.03272f }, { "e1d", 0.1109f }, { "e1s", 0.8644f }, { "e1r", 0.008409f }, { "e2a", 0.001063f }, { "e2d", 1.698f }, { "e2s", 0 }, { "e2r", 0.8734f }, { "unison", 4 }, { "detune", 0.05245f }, { "spread", 0.8832f }, { "chorus", 2 }, { "phAmt", 0.02595f }, { "rvTime", 0.5796f }, { "rvMix", 0.2926f }, { "volume", -2.5f }, { "chord", 5 } } },
        { "Molli 9 -stab", dMelody, 57, { { "o1pulse", 0.8095f }, { "o1pw", 0.06929f }, { "o1pwm", 0.4978f }, { "o2saw", 0.7123f }, { "o2pulse", 0.02741f }, { "o2fine", 42.73f }, { "ssDet", 0.7058f }, { "ssMix", 0.1281f }, { "lvl2", 0.4086f }, { "noise", 0.3694f }, { "l1rate", 7.58f }, { "l1amp", 0.1521f }, { "ftype", 5 }, { "cutoff", 20000 }, { "reso", 0.628f }, { "envAmt", 0.9161f }, { "keyTrack", 0.4088f }, { "e1a", 1.241f }, { "e1d", 0.003025f }, { "e1s", 0.2702f }, { "e1r", 0.01103f }, { "e2a", 0.008487f }, { "e2d", 1.687f }, { "e2s", 0 }, { "e2r", 1.856f }, { "unison", 2 }, { "detune", 0.4865f }, { "spread", 0.7294f }, { "chorus", 3 }, { "rvTime", 0.4244f }, { "rvMix", 0.463f }, { "volume", -2.5f }, { "rvWidth", 0.7635f }, { "chord", 10 } } },
        // NL3-henkinen stereo-unison (v0.3.0)
        { "Avautuva seinä", dNote, 57, { { "o2saw", 1 }, { "lvl2", 0.9f }, { "o2fine", 6 }, { "unison", 7 }, { "detune", 0.78f }, { "spread", 1 },
            { "hpf", 2 }, { "ftype", 1 }, { "cutoff", 160 }, { "reso", 0.3f }, { "envAmt", 0.85f }, { "keyTrack", 0.5f },
            { "e1a", 10 }, { "e1d", 10 }, { "e1s", 1 }, { "e1r", 4 }, { "e2a", 1.2f }, { "e2d", 1 }, { "e2s", 1 }, { "e2r", 4 },
            { "chorus", 0 }, { "rvType", 5 }, { "rvTime", 0.75f }, { "rvMix", 0.3f }, { "volume", -3 } } },
        { "Punainen seinä", dChords, 60, { { "o2saw", 1 }, { "lvl2", 0.8f }, { "o2fine", -5 }, { "unison", 6 }, { "detune", 0.75f }, { "spread", 1 },
            { "hpf", 2 }, { "cutoff", 9000 }, { "reso", 0.1f }, { "envAmt", 0.2f }, { "e1d", 0.8f }, { "e1s", 0.5f },
            { "e2a", 0.005f }, { "e2d", 1 }, { "e2s", 0.8f }, { "e2r", 0.6f }, { "chorus", 0 }, { "rvTime", 0.55f }, { "rvMix", 0.22f }, { "volume", -9 } } },
        { "Stereoseinä-liidi", dMelody, 69, { { "o2saw", 1 }, { "o2oct", 3 }, { "lvl2", 0.5f }, { "o2fine", 4 }, { "unison", 5 }, { "detune", 0.6f }, { "spread", 0.7f },
            { "cutoff", 6000 }, { "reso", 0.2f }, { "envAmt", 0.3f }, { "e1d", 0.4f }, { "e1s", 0.4f }, { "e2r", 0.3f }, { "chorus", 0 },
            { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlMix", 0.25f }, { "rvMix", 0.2f }, { "volume", -2 } } },
        // 4.12.2026: sovitettu Alpha Juno-2:n tehdaspatchiin B86 "What the" (Synthmanian demo, pidetyt kohdat):
        // pääsävel 8' (tuplasaha + vähän sahaa), DCO 2 32' (kaksi oktaavia alas) ja sub −1 okt, suodin auki, PWM 9,5 Hz
        { "Hoover (Alpha)", dHoover, 50, {
            { "o1saw", 0.19f }, { "o1pwsaw", 0.98f }, { "o1pw", 0.55f }, { "o1pwm", 0.53f },
            { "o2saw", 0.31f }, { "o2pwsaw", 0 }, { "o2pulse", 0.88f }, { "o2pw", 0.08f }, { "o2oct", 0 },
            { "lvl2", 0.35f }, { "sub", 0.99f },
            { "glide", 0.12f }, { "penvAmt", -12 }, { "penvTime", 0.35f }, { "bend", 12 },
            { "l1rate", 9.5f }, { "l1retrig", 0 }, { "l2rate", 0.7f },
            { "cutoff", 20000 }, { "reso", 0.31f }, { "envAmt", 0.2f }, { "e1d", 0.8f }, { "e1s", 0.4f },
            { "e2a", 0.004f }, { "e2s", 1 }, { "e2r", 0.25f },
            { "vmode", 2 }, { "unison", 3 }, { "detune", 0.11f }, { "spread", 0.21f },
            { "chorus", 3 }, { "rvMix", 0.17f }, { "rvTime", 0.4f }, { "volume", 2.5f } } },
        // v0.6.2: MRG LPF/a (ftype 20). Resonanssi ohentaa bassoa, DRIVE tuo sen takaisin
        { "MRG-happo", dBass, 36, {
            { "o1saw", 1 }, { "ftype", 20 }, { "cutoff", 260 }, { "reso", 0.82f }, { "drive", 0.55f }, { "envAmt", 0.6f },
            { "e1d", 0.22f }, { "e1s", 0 }, { "e2s", 1 }, { "e2r", 0.05f }, { "vmode", 2 }, { "glide", 0.04f }, { "glideMode", 2 },
            { "volume", 0 } } },
        // ------------------------------------------------------------------ v0.7: Pohjoinen (Nord Lead 3 -henkiset)
        // Sovitettu käyttäjän äänitteeseen "NL3 Nordish Nature" (5.12.2026) mittaamalla: kirkkaat padit (suodin auki, tiheä
        // stereo-unison ja kohina: 1-4 kHz lähes yhtä voimakas kuin 250-1000 Hz), FM-kellot (kantoaalto : modulaattori 8:1
        // hieman sivussa, osasäveliä yli 11 kHz:iin) ja pluckit (kirkas isku alle 50 ms, runko -20 dB noin 0,2 s:ssa).
        { "Pohjoinen: kirkas padi", dChords, 60, {
            { "o1super", 1 }, { "o2super", 1 }, { "o2oct", 3 }, { "lvl1", 0.8f }, { "lvl2", 1 }, { "noise", 0.15f }, { "ssDet", 0.45f }, { "ssMix", 0.8f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "keyTrack", 0 },
            { "e2a", 0.35f }, { "e2d", 2.0f }, { "e2s", 0.9f }, { "e2r", 1.6f }, { "velAmp", 0.3f },
            { "unison", 5 }, { "detune", 0.35f }, { "spread", 1 }, { "excAmt", 0.35f }, { "excHz", 3500 },
            { "rvMix", 0.25f }, { "rvTime", 0.7f }, { "volume", -6 } } },
        { "Pohjoinen: ilmapadi", dChords, 60, {
            { "o1saw", 0 }, { "o1pulse", 0.8f }, { "o1pw", 0.3f }, { "o1pwm", 0.5f }, { "o2saw", 0.7f }, { "o2oct", 3 }, { "o2fine", 6 }, { "lvl2", 0.5f },
            { "noise", 0.3f }, { "l1rate", 0.35f }, { "l1retrig", 0 },
            { "ftype", 16 }, { "cutoff", 12000 }, { "reso", 0.1f }, { "hpf", 2 }, { "envAmt", 0.15f }, { "e1a", 1.5f }, { "e1d", 3.0f }, { "e1s", 0.6f },
            { "e2a", 0.8f }, { "e2s", 1 }, { "e2r", 2.2f }, { "velAmp", 0.3f },
            { "unison", 3 }, { "detune", 0.4f }, { "spread", 0.7f }, { "chorus", 1 }, { "rvMix", 0.3f }, { "rvTime", 0.8f }, { "volume", -4 } } },
        { "Pohjoinen: lasipadi", dChords, 60, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1oct", 3 }, { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 2 }, { "o2fine", 4 },
            { "lvl1", 0.3f }, { "lvl2", 1 }, { "fm", 0.45f }, { "fmEnv", 0.2f }, { "noise", 0.03f },
            { "cutoff", 20000 }, { "ftype", 16 }, { "e1a", 1.2f }, { "e1d", 2.5f }, { "e1s", 0.4f },
            { "e2a", 0.5f }, { "e2s", 1 }, { "e2r", 2.0f }, { "velAmp", 0.3f },
            { "unison", 3 }, { "detune", 0.3f }, { "spread", 1 }, { "chorus", 2 }, { "rvMix", 0.3f }, { "rvTime", 0.8f }, { "volume", -5 } } },
        { "Pohjoinen: kähisevä kello", dChords, 60, {
            // DCO 1 ja 2 kolme oktaavia nuotin yläpuolella (2' + 12), suhde 1:1 hieman sivussa: kirkas, huojuva yläsävelsarja;
            // sub on pois. Soita matalalta (C2-C4).
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1oct", 4 }, { "o1semi", 12 }, { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 4 }, { "o2semi", 12 }, { "o2fine", 4 },
            { "lvl1", 0 }, { "lvl2", 1 }, { "fm", 0.65f }, { "fmEnv", 0.15f }, { "noise", 0.08f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "keyTrack", 0 }, { "e1a", 0.001f }, { "e1d", 1.5f }, { "e1s", 0.3f },
            { "e2a", 0.002f }, { "e2d", 4.0f }, { "e2s", 0.5f }, { "e2r", 2.5f }, { "velAmp", 0.4f },
            { "unison", 3 }, { "detune", 0.22f }, { "spread", 1 }, { "rvMix", 0.3f }, { "rvTime", 0.8f }, { "volume", -6 } } },
        { "Pohjoinen: FM-kello", dMelody, 72, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1oct", 2 }, { "o1semi", 7 }, { "o1fine", 12 }, { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 2 },
            { "lvl1", 0 }, { "lvl2", 1 }, { "fm", 0.15f }, { "fmEnv", 0.55f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "e1a", 0.001f }, { "e1d", 1.1f }, { "e1s", 0 }, { "e1r", 1.0f },
            { "e2a", 0.001f }, { "e2d", 2.8f }, { "e2s", 0 }, { "e2r", 2.0f }, { "velAmp", 0.6f },
            { "unison", 2 }, { "detune", 0.15f }, { "spread", 0.8f }, { "dlTime", 5 }, { "dlMix", 0.15f }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", 1 } } },
        { "Pohjoinen: rengaskello", dMelody, 72, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o2saw", 0 }, { "o2tri", 1 }, { "o2semi", 19 }, { "o2fine", 9 },
            { "lvl1", 0.5f }, { "lvl2", 0 }, { "ring", 1 },
            { "ftype", 16 }, { "cutoff", 14000 }, { "e2a", 0.001f }, { "e2d", 2.2f }, { "e2s", 0 }, { "e2r", 1.8f }, { "velAmp", 0.6f },
            { "unison", 2 }, { "detune", 0.2f }, { "spread", 0.8f }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", 2 } } },
        { "Pohjoinen: pluck", dMelody, 60, {
            { "o1saw", 1 }, { "o2saw", 0 }, { "o2pulse", 1 }, { "o2pw", 0.2f }, { "o2fine", 5 }, { "lvl2", 0.6f },
            { "ftype", 1 }, { "cutoff", 600 }, { "reso", 0.15f }, { "envAmt", 0.8f }, { "keyTrack", 0.6f }, { "velCut", 0.4f },
            { "e1a", 0.001f }, { "e1d", 0.09f }, { "e1s", 0 }, { "e1r", 0.09f },
            { "e2a", 0.001f }, { "e2d", 0.28f }, { "e2s", 0 }, { "e2r", 0.2f }, { "velAmp", 0.6f },
            { "dlTime", 3 }, { "dlFb", 0.3f }, { "dlMix", 0.12f }, { "rvMix", 0.1f }, { "volume", 2 } } },
        { "Pohjoinen: FM-pluck", dMelody, 60, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1oct", 3 }, { "o2saw", 0 }, { "o2sine", 1 }, { "o2tri", 0.3f },
            { "lvl1", 0 }, { "lvl2", 1 }, { "fm", 0.05f }, { "fmEnv", 0.7f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "e1a", 0.001f }, { "e1d", 0.09f }, { "e1s", 0 }, { "e1r", 0.09f },
            { "e2a", 0.001f }, { "e2d", 0.45f }, { "e2s", 0 }, { "e2r", 0.3f }, { "velAmp", 0.6f },
            { "dlTime", 3 }, { "dlFb", 0.35f }, { "dlMix", 0.15f }, { "rvMix", 0.15f }, { "volume", 3 } } },
        { "Pohjoinen: kirkas pluck", dMelody, 60, {
            { "o1super", 1 }, { "o2super", 1 }, { "o2oct", 3 }, { "lvl2", 0.5f }, { "ssDet", 0.4f }, { "ssMix", 0.7f }, { "noise", 0.1f },
            { "ftype", 16 }, { "cutoff", 2500 }, { "envAmt", 0.65f },
            { "e1a", 0.001f }, { "e1d", 0.25f }, { "e1s", 0.1f }, { "e1r", 0.3f },
            { "e2a", 0.001f }, { "e2d", 0.7f }, { "e2s", 0 }, { "e2r", 0.5f }, { "velAmp", 0.5f },
            { "unison", 3 }, { "detune", 0.3f }, { "spread", 1 }, { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlMix", 0.2f }, { "rvMix", 0.2f }, { "volume", 1 } } },
        // ------------------------------------------------------------------ v0.8: MORPH, sinin LEVEYS (sisäinen FM) ja delayn DAMP
        // Morph-presetit: modpyörä liu'uttaa B-tilaan (vibrato pyörästä pois: VIBR. 0)
        { "Pohjoinen: morph-padi", dChords, 60, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1pw", 0.15f }, { "o1pwm", 0.25f }, { "o1pwmSrc", 1 },
            { "o2super", 1 }, { "o2oct", 3 }, { "lvl1", 0.9f }, { "lvl2", 0.55f }, { "ssDet", 0.4f }, { "noise", 0.06f },
            { "l2rate", 0.2f }, { "l2cut", 0.3f },
            { "ftype", 16 }, { "cutoff", 2200 }, { "reso", 0.12f }, { "keyTrack", 0.3f },
            { "e2a", 0.4f }, { "e2d", 2.0f }, { "e2s", 0.9f }, { "e2r", 1.8f }, { "velAmp", 0.3f },
            { "unison", 4 }, { "detune", 0.35f }, { "spread", 1 }, { "mwVib", 0 }, { "morphSrc", 1 },
            { "dlTime", 6 }, { "dlFb", 0.45f }, { "dlDamp", 0.7f }, { "dlMix", 0.15f }, { "rvMix", 0.3f }, { "rvTime", 0.75f }, { "volume", -5 } },
          { { "cutoff", 18000 }, { "o1pw", 0.85f }, { "noise", 0.22f }, { "ssDet", 0.6f }, { "detune", 0.5f }, { "dlDamp", 0.15f }, { "excAmt", 0.4f } } },
        { "Pohjoinen: morph-kello", dMelody, 72, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1oct", 2 }, { "o1semi", 7 }, { "o1fine", 12 }, { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 2 },
            { "lvl1", 0 }, { "lvl2", 1 }, { "fm", 0.1f }, { "fmEnv", 0.4f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "e1a", 0.001f }, { "e1d", 0.9f }, { "e1s", 0 }, { "e1r", 0.9f },
            { "e2a", 0.001f }, { "e2d", 2.5f }, { "e2s", 0 }, { "e2r", 2.0f }, { "velAmp", 0.6f },
            { "unison", 2 }, { "detune", 0.15f }, { "spread", 0.8f }, { "mwVib", 0 }, { "morphSrc", 1 },
            { "dlTime", 5 }, { "dlFb", 0.35f }, { "dlDamp", 0.6f }, { "dlMix", 0.15f }, { "rvMix", 0.3f }, { "rvTime", 0.7f }, { "volume", 1 } },
          { { "fm", 0.45f }, { "fmEnv", 0.75f }, { "e1d", 2.0f }, { "o1fine", -20 }, { "e2d", 4.5f } } },
        { "Pohjoinen: dual sine -lead", dMelody, 60, {
            // sini, jonka LEVEYS (sisäinen FM) seuraa ENV 1:tä PWM:n kautta: kirkas alku, pyöreä häntä
            { "o1saw", 0 }, { "o1sine", 1 }, { "o1pw", 0.1f }, { "o1pwm", 0.8f }, { "o1pwmSrc", 2 },
            { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 3 }, { "o2fine", 5 }, { "o2pwm", 0.5f }, { "o2pwmSrc", 2 }, { "lvl2", 0.45f },
            { "ftype", 16 }, { "cutoff", 20000 }, { "e1a", 0.001f }, { "e1d", 0.35f }, { "e1s", 0.25f }, { "e1r", 0.3f },
            { "e2a", 0.002f }, { "e2d", 1.0f }, { "e2s", 0.7f }, { "e2r", 0.3f },
            { "vmode", 2 }, { "glide", 0.06f }, { "glideMode", 2 }, { "unison", 2 }, { "detune", 0.18f }, { "spread", 0.7f },
            { "dlTime", 5 }, { "dlFb", 0.4f }, { "dlDamp", 0.55f }, { "dlMix", 0.2f }, { "rvMix", 0.15f }, { "volume", 2 } } },
        { "Pohjoinen: Avaruusasema", dChords, 60, {
            { "ftype", 16 }, { "cutoff", 17500 }, { "keyTrack", 0 }, { "e1a", 0.46f }, { "e1d", 2.7f },
            { "e1s", 0.82f }, { "e1r", 1.8f }, { "e2a", 0.32f }, { "e2s", 0.92f }, { "e2r", 2.3f },
            { "unison", 3 }, { "detune", 0.38f }, { "spread", 0.76f }, { "rvTime", 0.74f }, { "rvMix", 0.24f },
            { "l1rate", 0.08f }, { "l1retrig", 0 }, { "l1exc", 0.52f }, { "excHz", 4150 }, { "excAmt", 0.39f },
            { "volume", -6 }, { "lvl1", 0.70f }, { "o1super", 1 }, { "ssMix", 0.6f }, { "ssDet", 0.41f }, { "o2oct", 3 },
            { "o2fine", 5 }, { "o2pulse", 0.28f }, { "o2pwm", 0.4f }, { "o2pwmSrc", 1 }, { "lvl2", 0.60f },
            { "noise", 0.105f }, { "shine", 0.62f } } },
        { "Pohjoinen: Valoverho", dChords, 60, {
            { "ftype", 16 }, { "cutoff", 17500 }, { "keyTrack", 0 }, { "e1a", 0.46f }, { "e1d", 2.7f },
            { "e1s", 0.82f }, { "e1r", 1.8f }, { "e2a", 0.32f }, { "e2s", 0.92f }, { "e2r", 2.3f },
            { "unison", 3 }, { "detune", 0.38f }, { "spread", 0.76f }, { "rvTime", 0.74f }, { "rvMix", 0.24f },
            { "l1rate", 0.08f }, { "l1retrig", 0 }, { "l1exc", 0.52f }, { "excHz", 4150 }, { "excAmt", 0.39f },
            { "volume", -6 }, { "o1saw", 0.5f }, { "o1pwsaw", 0.67f }, { "o1pwm", 0.72f }, { "o1pwmSrc", 1 },
            { "o2saw", 0 }, { "o2sine", 1 }, { "o2oct", 3 }, { "o2fine", -6 }, { "lvl2", 0.54f },
            { "fm", 0.13f }, { "fmEnv", 0.1f }, { "chorus", 1 }, { "shine", 0.67f } } },
        { "Pohjoinen: Jääkide", dMelody, 72, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o2saw", 0 }, { "o2sine", 1 }, { "lvl1", 0 },
            { "lvl2", 0.8f }, { "ftype", 16 }, { "cutoff", 18000 }, { "e1a", 0.001f }, { "e1s", 0 },
            { "e1r", 0.41f }, { "e2a", 0.002f }, { "e2d", 3.4f }, { "e2s", 0 }, { "e2r", 2.5f },
            { "spread", 0.73f }, { "rvTime", 0.72f }, { "rvMix", 0.26f }, { "dlMix", 0.12f }, { "dlTime", 5 },
            { "volume", 1 }, { "o1oct", 3 }, { "o1fine", 6 }, { "fm", 0.18f }, { "fmEnv", 0.47f },
            { "e1d", 0.45f }, { "shine", 0.73f } } },
        { "Pohjoinen: Hopeakello", dMelody, 72, {
            { "o1saw", 0 }, { "o1sine", 1 }, { "o2saw", 0 }, { "o2sine", 1 }, { "lvl1", 0 },
            { "lvl2", 0.8f }, { "ftype", 16 }, { "cutoff", 18000 }, { "e1a", 0.001f }, { "e1s", 0 },
            { "e1r", 0.41f }, { "e2a", 0.002f }, { "e2d", 3.4f }, { "e2s", 0 }, { "e2r", 2.5f },
            { "spread", 0.73f }, { "rvTime", 0.72f }, { "rvMix", 0.26f }, { "dlMix", 0.12f }, { "dlTime", 5 },
            { "volume", 1 }, { "o1semi", 9 }, { "o1fine", -12 }, { "o2oct", 3 }, { "o2pw", 0.31f },
            { "fm", 0.21f }, { "fmEnv", 0.4f }, { "e1d", 0.84f }, { "shine", 0.56f }, { "unison", 2 },
            { "detune", 0.17f }, { "excAmt", 0.23f } } },
        { "Alpha: PWM-saha", dNote, 48, {
            { "o1saw", 0 }, { "o1pwsaw", 1 }, { "o1alpha", 1 }, { "o1pwm", 0.78f },
            { "l1rate", 0.45f }, { "analog", 0 }, { "cutoff", 18000 }, { "e2s", 1 }, { "e2r", 0.12f } } },
        { "Alpha: Kupariverho", dChords, 60, {
            { "o1saw", 0.15f }, { "o1pwsaw", 0.92f }, { "o1alpha", 1 }, { "o1pwm", 0.75f },
            { "l1rate", 0.35f }, { "l1retrig", 0 }, { "sub", 0.13f }, { "cutoff", 6500 }, { "reso", 0.15f },
            { "e2a", 0.22f }, { "e2s", 0.95f }, { "e2r", 0.7f }, { "chorus", 2 }, { "volume", -3 } } },
    };
    auto pair = [&] (const char* title, std::string_view left, std::string_view right, float mix, float gain)
    {
        auto get = [&] (std::string_view key) -> const Preset&
        {
            auto it = std::find_if (bank.begin(), bank.end(), [key] (const Preset& pr) { return key == pr.name; });
            return bank.at ((size_t) (it - bank.begin()));
        };
        Preset pr = get (left);
        pr.sourceA = (int) (&get (left) - bank.data());
        pr.sourceB = (int) (&get (right) - bank.data());
        pr.name = title;
        pr.demo = dChords;
        pr.second = get (right).values;
        pr.values.emplace_back ("layerOn", 1.0f);
        pr.values.emplace_back ("balance", mix);
        pr.values.emplace_back ("volume", gain);
        bank.push_back (std::move (pr));
    };
    pair ("Duo: Kiertorata", "Pohjoinen: Jääkide", "Pohjoinen: Avaruusasema", 0.58f, -3.0f);
    pair ("Duo: Kuparikello", "Alpha: Kupariverho", "Pohjoinen: Hopeakello", 0.42f, -2.0f);
    pair ("Duo: Revontulet", "Pohjoinen: Valoverho", "Alpha: Kupariverho", 0.43f, -4.0f);
    bank.push_back ({ "Dual: Lasikehä", dMelody, 72, {
        { "o1saw", 0 }, { "o1sine", 1 }, { "o1dual", 0.31f }, { "o1harm", 3 }, { "lvl1", 0.64f },
        { "o2saw", 0 }, { "o2sine", 1 }, { "o2dual", 0.24f }, { "o2harm", 5 }, { "o2fine", 6 },
        { "lvl2", 0.54f }, { "fm", 0.09f }, { "fmEnv", 0.25f }, { "shine", 0.48f },
        { "e1a", 0.025f }, { "e1midTime", 0.35f }, { "e1midLevel", 0.29f }, { "e1d", 1.4f },
        { "e1s", 0.05f }, { "e1r", 0.6f }, { "e2a", 0.004f }, { "e2d", 3.5f }, { "e2s", 0 },
        { "e2r", 1.9f }, { "rvMix", 0.24f }, { "dlMix", 0.12f }, { "volume", -3 } } });
    bank.push_back ({ "Alpha: Aallokko", dChords, 60, {
        { "o1saw", 0 }, { "o1pwsaw", 0.65f }, { "o1alpha", 1 }, { "o1pwm", 0.67f },
        { "o1sine", 0.67f }, { "o1dual", 0.42f }, { "o1harm", 3 }, { "l1rate", 0.27f },
        { "o2saw", 0.45f }, { "o2sine", 0.6f }, { "o2dual", 0.27f }, { "o2harm", 5 },
        { "lvl2", 0.62f }, { "o2fine", -7 }, { "envAmt", 0.53f }, { "cutoff", 970 }, { "reso", 0.15f },
        { "e1a", 0.32f }, { "e1midTime", 0.83f }, { "e1midLevel", 0.15f }, { "e1d", 2.4f },
        { "e1s", 0.78f }, { "e1r", 1.3f }, { "e2a", 0.65f }, { "e2midTime", 1.15f },
        { "e2midLevel", 0.47f }, { "e2d", 2.9f }, { "e2s", 0.87f }, { "e2r", 2.1f },
        { "chorus", 2 }, { "rvMix", 0.23f }, { "volume", -4 } } });
    return bank;
    }();
    return p;
}
} // namespace jp
