# Dr. Barlo Valiant v1.0 (Windows 64-bit VST3)

Elektro gitar icin tasarlanmis, tamamen beyaz-kutu algoritmik **Cift Kanalli Butik Ingiliz Lambali Amfi (EF86 + 2204 3/4-Stage Cascade) + SS Katot-Bias Guc Kati (EL84 / 5881 / EL34 + VINTAGE/HIGH B+) + Post-Amp GE-7 & 666 Hz EQ** VST3 eklentisi.

## Mimari & Ozellikler
- **Kanal 1 (`EF86 PENTODE` - TMB Yok):**
  - Tek `EF86` pentot kati + 6 konumlu Rotary bas kuplaj filtresi (`500pF / 1nF / 2.2nF / 4.7nF / 10nF / 22nF`) + `VOL`.
  - Preamfi `B+` gerilimi (`265 V -> 325 V`) dogrudan EF86 ekran izgarasi headroom'unu, transient slew hizini ve 3D canliligi belirler.
- **Kanal 2 (`2204 CASCADE` - Solo Odakli):**
  - `3 / 4 STAGE` secmeli `12AX7` cascade + `BRIGHT (OFF / 250pF / 1nF)` + `10k` Cold Clipper (oncesinde nazik ~84 Hz sub-bas suzgeci) + DC-Kuplajli Katot Izleyici + Marshall `33k / 500pF` TMB.
- **Guc Kati (Sadece SS Dogrultucu + Katot Bias + Dinamik Histerezis OT):**
  - **`EL84` (`1974 OT`, `8k`):** `VINTAGE 320V (->305V)` / `HIGH 355V (->338V)` | Pre `265V / 295V`
  - **`5881` (`JTM45 OT`, `5.8k`):** `VINTAGE 425V (->402V)` / `HIGH 475V (->450V)` | Pre `285V / 318V`
  - **`EL34` (`Plexi OT`, `3.6k`):** `VINTAGE 450V (->425V)` / `HIGH 500V (->472V)` | Pre `290V / 325V`
  - Gercek **`NFB: OFF / LIGHT (~4 dB)`** geri besleme halkasi ve faz cevirici cikisinda sifir kayipli **`HI-CUT`**.
- **Post-Amp `GE-7` + `666 Hz` Cift Shelf (`EQ IN/OUT` + `EQ FLAT`)** & **`OS: 2x / 4x / 8x` + `AUTO 8x MIXDOWN`**.
