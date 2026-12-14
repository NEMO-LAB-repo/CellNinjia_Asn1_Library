# CellNinja ASN.1 Decoder Library

A shared C library for decoding Qualcomm modem diagnostic log packets (LTE and NR5G) using ASN.1-defined message structures. 

## Building

### Prerequisites

- GCC with shared library support
- [asn1c](https://github.com/vlm/asn1c) — check out the `velichkov_s1ap_plus_option_group` branch and install it

```sh
git clone https://github.com/vlm/asn1c.git
cd asn1c
git checkout velichkov_s1ap_plus_option_group
autoreconf -iv
./configure
make
sudo make install
```

### Compile the library

```sh
cd asn1_group

# Step 1: Generate C source files from all ASN.1 schemas
./ASN1_compile.sh

# Step 2: Remove the standalone entry point (not needed for shared library)
rm converter-example.c

# Step 3: Build the shared library
gcc -fPIC -shared -o libcellninja_asn1.so *.c -I.
```

The output is `libcellninja_asn1.so`, which can be loaded dynamically by the CellNinja_desktop.

---

## Contributing a New Message Type or New Message Version

To add decoding support for a new log message, follow these steps:

### 1. Add the ASN.1 schema

Place your `.asn1` file in `asn1_group/`. Name it after the message type, e.g.:

```
asn1_group/NR5G_MAC_MyNewMessage.asn1
```

### 2. Register the schema in the compile script

Add an `asn1c` invocation to [asn1_group/ASN1_compile.sh](asn1_group/ASN1_compile.sh):

```sh
asn1c -S /usr/local/share/asn1c \
  -fcompound-names -fskeletons-copy -findirect-choice \
  -fincludes-quoted -fno-include-deps -pdu=auto \
  NR5G_MAC_MyNewMessage.asn1
```

### 3. Implement the decoder

Create `asn1_group/BXXX_cb_dcall.c` with your decode function.  
Look at an existing implementation such as [asn1_group/B885_cb_dcall.c](asn1_group/B885_cb_dcall.c) as a reference.

### 4. Register the decoder in host.h and host.c

In [asn1_group/host.h](asn1_group/host.h), declare your function.  
In [asn1_group/host.c](asn1_group/host.c), add a dispatch entry that maps the log code `0xBXXX` and version to your decode function.


---

## Supported Message Types

### LTE

| # | Message Name | Log Code | Version |
|---|---|---|---|
| 1 | LTE RLC DL AM Control PDU | 0xB083 | 48 |
| 2 | LTE PDCP DL Data PDU | 0xB0A1 | 53 |
| 3 | LTE PDCP UL Delay Statistics | 0xB0B6 | 56 |
| 4 | LTE RRC Supported CA Combos | 0xB0CD | 41 |
| 5 | LTE LL1 Serving Cell Measurement Results | 0xB116 | 21 |
| 6 | LTE LL1 PCFICH Decoding Results | 0xB12A | 161 |
| 7 | LTE LL1 RACH TX Report | 0xB144 | 161 |
| 8 | LTE ML1 Random Access Request MSG1 Report | 0xB167 | 40 |
| 9 | LTE ML1 Random Access Response MSG2 Report | 0xB168 | 24 |
| 10 | LTE UE Identification Message MSG3 Report | 0xB169 | 40 |
| 11 | LTE Contention Resolution Message MSG4 Report | 0xB16A | 1 |
| 12 | LTE ML1 DCI Information Report | 0xB16C | 49 |
| 13 | LTE ML1 GM TX Report | 0xB16D | 49 |
| 14 | LTE ML1 PDSCH Stat Indication | 0xB173 | 48 |
| 15 | LTE ML1 S Criteria Check Procedure | 0xB17A | 1 |
| 16 | LTE ML1 Idle Measurement Request | 0xB17D | 1 |
| 17 | LTE ML1 Serving Cell Measurements And Evaluation | 0xB17F | 5 |
| 18 | LTE ML1 Intra Frequency Cell Reselection Payload | 0xB181 | 1 |
| 19 | LTE ML1 CA Metrics Log Packet | 0xB184 | 50 |
| 20 | LTE ML1 AdvRx IC Cell List | 0xB18F | 54 |
| 21 | LTE ML1 Cell Measurement Results | 0xB196 | 41 |
| 22 | LTE ML1 Serving Cell Information | 0xB197 | 2 |
| 23 | LTE ML1 Common DC Offset | 0xB1B2 | 49 |
| 24 | LTE RRC OTA Packet | 0xB0C0 | 16.1.0 |
| 25 | LTE ML1 DCI Information Report | 0xB16C | 48 (2026-12-09) |
| 26 | LTE MAC UL Transport Block | 0xB064 | 1 (2026-12-09) |
| 27 | LTE LL1 PUSCH Tx Report | 0xB139 | 161 (2026-12-09) |
| 28 | LTE PDCP DL Data PDU | 0xB0A1 | 55 (2026-12-11) |
| 29 | LTE LL1 Serving Cell Measurement Results | 0xB116 | 22 (2026-12-11) |
| 30 | LTE ML1 DCI Information Report | 0xB16C | 50 (2026-12-11) |
| 31 | LTE ML1 GM TX Report | 0xB16D | 51 (2026-12-11) |
| 32 | LTE ML1 PDSCH Stat Indication | 0xB173 | 50 (2026-12-11) |
| 33 | LTE ML1 AdvRx IC Cell List | 0xB18F | 57 (2026-12-11) |
| 34 | LTE ML1 Cell Measurement Results | 0xB196 | 42 (2026-12-11) |
| 35 | LTE ML1 Common DC Offset | 0xB1B2 | 50 (2026-12-11) |
| 36 | LTE RRC OTA Packet | 0xB0C0 | packet v30 header (2026-12-11) |

### NR5G

| # | Message Name | Log Code | Version |
|---|---|---|---|
| 1 | NR5G NAS SM5G Plain OTA Outgoing Msg | 0xB800 | 1 |
| 2 | NR5G NAS Plain Message Container | 0xB814 | 1 |
| 3 | NR5G NAS MM5G NSSAI Info | 0xB815 | 1 |
| 4 | NR5G NAS MM5G State | 0xB80C | 1 |
| 5 | NR5G RRC OTA Packet | 0xB821 | 15.10.0 / 16.6.0 / 17.2.0 |
| 6 | NR5G RRC MIB Info | 0xB822 | 1 |
| 7 | NR5G RRC Serving Cell Info | 0xB823 | 4 |
| 8 | NR5G RRC Configuration Info | 0xB825 | 8 |
| 9 | NR5G RRC Supported CA Combos | 0xB826 | 7 |
| 10 | NR5G PDCP DL Data Pdu | 0xB840 | 6 |
| 11 | NR5G PDCP DL Rbs Stats | 0xB842 | 5 |
| 12 | NR5G RLC DL Stats | 0xB84D | 196608 |
| 13 | NR5G RLC DL Status PDU | 0xB84E | 1 |
| 14 | NR5G L2 DL Config | 0xB84B | 5 |
| 15 | NR5G L2 DL DATA PDU | 0xB857 | 6 |
| 16 | NR5G PDCP UL Stats | 0xB860 | 9 |
| 17 | NR5G PDCP UL Control Pdu | 0xB861 | 196609 |
| 18 | NR5G RLC UL Stats | 0xB868 | 4 |
| 19 | NR5G RLC UL Status PDU | 0xB869 | 196609 |
| 20 | NR5G L2 UL Data PDU | 0xB870 | 196611 |
| 21 | NR5G L2 UL Config | 0xB871 | 5 |
| 22 | NR5G L2 UL TB | 0xB872 | 4 / 196616 / 131073 (2026-12-09) |
| 23 | NR5G L2 UL BSR | 0xB873 | 196611 |
| 24 | NR5G MAC UL TB Stats | 0xB881 | 196609 |
| 25 | NR5G MAC UL Physical Channel Schedule Report | 0xB883 | 196623 |
| 26 | NR5G MAC DCI Info | 0xB885 | 131077 / 196617 |
| 27 | NR5G MAC DL TB Report | 0xB886 | 3 |
| 28 | NR5G MAC PDSCH Status | 0xB887 | 5 / 196611 |
| 29 | NR5G MAC PDSCH Stats | 0xB888 | 196608 |
| 30 | NR5G MAC RACH Trigger | 0xB889 | 196615 |
| 31 | NR5G MAC CDRX Events Info | 0xB890 | 131073 |
| 32 | NR5G MAC UCI Information | 0xB89B | 2 / 196608 |
| 33 | NR5G MAC Flow Control | 0xB89C | 131073 |
| 34 | NR5G MAC CSF Report | 0xB8A7 | 131073 / 196613 |
| 35 | NR5G LL1 FW Serving FTL | 0xB8DD | 7 |
| 36 | NR5G LL1 FW RX Control AGC | 0xB8C9 | 131072 |
| 37 | NR5G ML1 Searcher Measurement Database Update Ext | 0xB97F | 131081 |
| 38 | NR5G ML1 Searcher Conn Eval | 0xB96F | 131075 |
| 39 | NR5G ML1 Antenna Switch Diversity | 0xB98F | 131074 |
| 40 | NR5G ML1 Search HO Acq Confirm | 0xB9BF | 131079 |



**2026-12-09 — LTE B16C / B064**
- `host.c`: 0xB16C and 0xB064 are now in the log-code ↔ index maps (102 / 103, message names "LTE ML1 DCI Information
  Report" / "LTE MAC UL Transport Block"), so `S_D_V_decode` reaches them.  `case 0xB16C` dispatches on the version:
  48 → `decode_B16C_v48()`, any other version → `decode_B16C()` as before.  `case 0xB064` → `decode_B064()`.
- `decode_B16C_v48()` (B16C_v48_cb_dcall.c) now calls the full decoder `NVD_B16C_v48_cb_dcall.c` (schema
  `NVD_B16C_v48.asn1`): record header, UL grant, PDCCH order / TPC DCI and every DL grant.  Verified against the
  text log: 1000 samples, 100% of fields.
- `decode_B064()` now also prints the MAC sub-headers of each transport block (E bit, LCID, fixed-size flag, F bit and
  length) and the remaining header bytes ("un-decoded fields"), and skips the subpacket alignment padding.  Verified:
  284 samples / 6,740 transport blocks, 100% of fields.
- Added the missing headers `B064_cb_dcall.h` and `B16C_v48_cb_dcall.h` (the library did not compile without them).

**2026-12-09 — all LTE log codes reachable + version guard**
- `host.c`: the remaining 22 LTE log codes that had a `case` in `S_D_V_decode` but no map entry are now in the four
  maps (index 104–125): B083 104, B0A1 105, B0B6 106, B0CD 107, B116 108, B12A 109, B144 110, B167 111, B168 112,
  B169 113, B16A 114, B16D 115, B173 116, B17A 117, B17D 118, B17F 119, B181 120, B184 121, B18F 122, B196 123,
  B197 124, B1B2 125.
- LTE packets carry a 1-byte version (the 4-byte field reads e.g. 0x5030 for B16C v48), so the version is taken as
  `version_4B & 0xFF`.  `case 0xB16C` now tests `(version_4B & 0xFF) == 48` (before, real v48 packets fell to
  `decode_B16C()`).
- New `lte_version_supported()` at the start of `S_D_V_decode`: for an LTE log code whose version the library has no
  decoder for, it prints `Unsupported version N for logcode 0xXXXX, not decoded` and returns 0 instead of letting the
  old decoder hit `exit()`.  Supported LTE versions: B083 48, B0A1 53, B0B6 56, B0CD 41, B116 21, B12A 161, B144 161,
  B167 40, B168 24, B169 40, B16A 1, B16C 48/49, B064 1, B16D 49, B173 48, B17A 1, B17D 1, B17F 5, B181 1, B184 50,
  B18F 54, B196 41, B197 2, B1B2 49.  NR5G and RRC log codes are not affected.
- B16C DL grants 2..7: the text log prints only the first DL grant ("DL Info"), so grants 2+ cannot be compared
  value by value.  Structural check over 19,750 records: unused DL slots are all zero, every extra grant has
  Present=1 and CC Id 1 or 2 (carrier-aggregation patterns (0,1,2), (0,1), (0,2), (1,2)), all fields in valid
  ranges, same 8-byte layout as the v49 `decode_B16C()`.

**2026-12-09 — messages/versions decoded by NSDI26_Yuxin_Cellninjia but missing here**
- 0xB872 v131073 (NR5G L2 UL TB): new `B872_v131073_cb_dcall.c` + `NR5G_L2_UL_TB_v131073.asn1`.  Same structure as
  v196616 except the TB block is 20 bytes instead of 24 (4 fewer reserved bytes) and MCE Length sits at TB byte 16
  instead of 20.  `case 0xB872` now sends version 131073 to `decode_NR5G_L2_UL_TB_v131073()` (before, it was decoded
  with the v196616 layout and every field after the first TB was wrong); v4 and v196616 are unchanged.  Verified on
  1,050 samples: TB count, Slot, FN, Harq ID, Numerology, Grant Size, Bytes Built, MCE Length 100%; S-BSR / L-BSR /
  S-PHR contents >99.9% (MCE parsing is the existing v196616 code, which stops at an unknown MCE type).
- 0xB139 v161 (LTE LL1 PUSCH Tx Report): new `NVD_B139_v161.asn1` / `NVD_B139_v161_cb_dcall.c` (all 51 record
  fields; NSDI26 only extracted Current SFN SF, Redund Ver and PUSCH TB Size).  Map index 126, `case 0xB139` in
  `S_D_V_decode` (version byte `version_4B & 0xFF` = 161; other versions print Unsupported).  Verified on 2,887
  samples: 100% of fields.  Fields constant in every sample (UL/DL Carrier Index, Frequency Hopping, Mirror Hopping,
  Resource Allocation Type, Enable UL DMRS OCC, UE SRS, SRS Occasion, Start/Num RB Cluster1, ACK Payload[1..3],
  ACK/NAK Inp Length 1, Ack Nack Late, Drop PUSCH, PUSCH Digital Gain, CQI Payload[3..10]) have unverified positions.
- 0xB992 v131074 (NR5G ML1 AFC Services): new `NVD_B992_v131074.asn1` / `NVD_B992_v131074_cb_dcall.c`, decoded
  through `nvd_glue_decode()`; map index 127.  Header (Slot, SubFrame, SFN, SCS, Log Type, Num CC), LOOP_STATE data
  (CC ID, R02, R03, R04, 4 SNR values = 10*log10(raw/65536)) and INIT_ERR data (CC ID, Uncertainty, R0, Init Freq
  Error Raw).  Verified on 1,000 samples: 100% of fields.

**2026-12-11 — B12A / B17F decode errors (crashed the whole offline decode)**
- Both decoders call `exit(65)` when `uper_decode` fails, so one bad packet stopped `decoder` for the rest of the
  log.  Cause in both: an ENUMERATED type with fewer values than its bit field can hold.  Found on the Canada LTE
  logs (`Canada_cellninjia_debug/raw_20261209-120914.log`, 4-carrier CA).
- 0xB12A v161 `LTE_LL1_PCFICH_Decoding_Results.asn1`: `Carrier-Index` (2 bits) only had pcc/scc/scc2; added
  `scc3 (3)`.  1,574 of 11,676 B12A packets in that log have carrier index 3; all now decode with a record count that
  matches the header.
- 0xB17F v5 `LTE_ML1_Serving_Cell_Measurements_And_Evaluation.asn1`: `Measurement-rules` (4 bits) only had 0..9;
  added `unknown10`..`unknown15`.  8 of 40 B17F packets in that log carry 15.
- `B181_cb_dcall.c`: `printf("cell : [%d]\n")` had no argument, so it printed an arbitrary value.  Now prints the cell
  index `k`.
- Rebuilt the whole library (asn1c mouse07410 `6820b42`, the last commit before the 2026-12-09 build).  Regression on the
  validation set plus both Canada logs (49,771 packets), compared with the previous .so: 48,165 packets identical,
  1,582 previously crashing packets now decoded, 12 differ only in the B181 cell index line, 12 (B821 v17) only in
  debug pointer addresses.  No other change.  Backup, changed files, .so and scripts:
  `new_version_decoders/b12a_b17f_fix_20261211/`.

**2026-12-11 — new LTE versions from the Canada logs**
- Eight LTE versions in the Canada logs were rejected as "Unsupported version", and B0C0 v30 went through the v26/v27
  header.  No ground-truth text exists for these versions.  Each layout was derived from the previous version's QXDM
  ground truth (validation set), packet structure (length equations, always-zero bits) and cross-checks against other
  messages in the same capture (B0C0, B184, B197, B12A, RACH reports).  Each new `<CODE>_v<NEW>_cb_dcall.c` is checked
  field by field against an independent Python parse.  The new decoders do not call `exit()`.
- `host.c`: the versions are added to `lte_version_supported()` and dispatched on `version_4B & 0xFF` inside the existing
  `case`.  Other versions are unchanged.

| code | version | change | key evidence |
|---|---|---|---|
| B0A1 | 55 | header 10 -> 12 B (new payload-length field), meta entry 39 -> 40 B (`LTE_PDCP_DL_Data_PDU_v55.asn1`) | `12+16 nRB+40 nMeta == len` 193/193; end-start+1 = pkts 1005/1005; PDCP COUNT continuous across packets |
| B116 | 22 | none, routed to `decode_B116` | SFN vs. time 2604/2604; cell ID = serving or neighbour PCI; BW = B184 99% |
| B16C | 50 | DL grant: fields from bit 7 up shifted by one bit; RNTI type and aggregation level located (`..._DCI_Information_Report_v50.asn1`) | 3GPP UE-specific search space 94.0% (old layout 45.4%); 11/11 MSG4 grants = Temp C-RNTI; P-RNTI only in subframe 9 |
| B16D | 51 | record +8 B (constant unknown tail); header word re-packed; TBS 13 bits (`LTE_ML1_GM_TX_Report_v51.asn1`) | PUSCH HARQ id = (10 SFN + sf) mod 8 in 12312/12312; TX power <= CC max 100%; MCS/TBS match 3GPP tables |
| B173 | 50 | record header: RB byte removed, layers/TBs/cell index moved up 1 byte; cell index 0..3 (`..._PDSCH_Stat_Indication_v50.asn1`) | NDI/RV/HARQ behaviour; RA-RNTI/Temp-C counts = MSG2/MSG4 reports; RBs <= carrier BW |
| B18F | 57 | 12-byte trailer removed; neighbour cell types 6/7 (new, unnamed); FW mode 2 bits (`..._AdvRx_IC_Cell_List_v57.asn1`) | serving PCI+EARFCN = B0C0 header 2518/2518; per-carrier = B184 98.8% |
| B196 | 42 | header bytes 2-3 now an unknown 16-bit value; cell records unchanged (`..._Cell_Measurement_Results_v42.asn1`) | RSRQ = RSRP - RSSI + 10log10(N) in 99.7%; PCell PCI listed first 2191/2191 |
| B1B2 | 50 | values int32 Q16.16 -> int16; antenna bitmask gone; record count/SFN decoded (`..._Common_DC_Offset_v50.asn1`) | `12+12n == len` 7282/7282; band matches EARFCN 100%; SFN vs. time 96% |
| B0C0 | v30 | 3 extra header bytes = segmentation info; v26/v27 channel numbering; segments joined (`B0C0_v16_1_0_cb_dcall.c`) | payload = 24+len 1274/1274; consistent RRC call flow; 9/9 split UE capability messages decode after joining |

- Result on both Canada logs: 0 "Unsupported version", 0 decode errors, 0 aborts.  Regression on the validation set: all
  old-version outputs byte-identical.
- Still unknown, printed raw or as `unknownN`: B18F cell types 6/7; B16C DL bit 36 and header byte 3; B16D header
  bits 15..6 and the 8-byte record tail; B196 header bytes 2-3; B1B2 entry key and I/Q naming; B0A1 meta byte 12.
  B0C0 channel 3 (probably BCCH) is still not decoded; no version ever had a BCCH branch.
- Per-message reports, backup of the replaced files, changed files, .so and analysis scripts:
  `new_version_decoders/lte_new_versions_20261211/`.

### NR5G — new versions (new_version_decoders, 2026-12-09)

These versions are decoded by the generated `NVD_<code>_v<version>_cb_dcall.c` files (ASN.1 modules
`NVD_<code>_v<version>.asn1`, registered at the end of `ASN1_compile.sh`). `host.c` `S_D_V_decode` first calls
`nvd_glue_decode()` (`nvd_glue.c`), which intercepts only these exact (log code, version) pairs; every other version
goes to the existing decoders unchanged. Field positions were derived and verified against the text-log JSON
(Binary hex as input); pass rates below are per-sample full-match and per-field rates of the C decoders.
Generator, specs and verification scripts: `new_version_decoders/decoder/` (see `README_CN.md` there).

| # | Message Name | Log Code | Version | Samples | Full-match | Field values |
|---|---|---|---|---|---|---|
| 1 | NR5G RRC MIB Info | 0xB822 | 131072 | 198 | 100.0% | 100.00% |
| 2 | NR5G RRC MIB Info | 0xB822 | 3 | 10 | 100.0% | 100.00% |
| 3 | NR5G RRC Serving Cell Info | 0xB823 | 196608 | 17 | 100.0% | 100.00% |
| 4 | NR5G RRC Configuration Info | 0xB825 | 131072 | 86 | 100.0% | 100.00% |
| 5 | NR5G RRC Configuration Info | 0xB825 | 196611 | 63 | 98.4% | 99.97% |
| 6 | NR5G PDCP DL Data Pdu | 0xB840 | 131073 | 797 | 100.0% | 100.00% |
| 7 | NR5G PDCP DL Data Pdu | 0xB840 | 196608 | 1000 | 99.8% | 99.99% |
| 8 | NR5G PDCP DL Rbs Stats | 0xB842 | 6 | 1000 | 100.0% | 100.00% |
| 9 | NR5G L2 DL Config | 0xB84B | 131073 | 115 | 98.3% | 99.94% |
| 10 | NR5G L2 DL Config | 0xB84B | 196609 | 60 | 98.3% | 99.99% |
| 11 | NR5G RLC DL Stats | 0xB84D | 4 | 1000 | 100.0% | 100.00% |
| 12 | NR5G PDCP UL Stats | 0xB860 | 131074 | 658 | 99.7% | 100.00% |
| 13 | NR5G PDCP UL Stats | 0xB860 | 196611 | 1000 | 99.8% | 100.00% |
| 14 | NR5G RLC UL Stats | 0xB868 | 131072 | 1004 | 100.0% | 100.00% |
| 15 | NR5G RLC UL Stats | 0xB868 | 196609 | 1000 | 100.0% | 100.00% |
| 16 | NR5G L2 UL Config | 0xB871 | 131073 | 266 | 99.2% | 99.98% |
| 17 | NR5G L2 UL Config | 0xB871 | 196612 | 101 | 74.3% | 98.08% |
| 18 | NR5G MAC UL TB Stats | 0xB881 | 131073 | 1000 | 100.0% | 100.00% |
| 19 | NR5G MAC UL TB Stats | 0xB881 | 131074 | 1057 | 100.0% | 100.00% |
| 20 | NR5G MAC UL Physical Channel Schedule Report | 0xB883 | 131083 | 1000 | 99.2% | 99.99% |
| 21 | NR5G MAC UL Physical Channel Schedule Report | 0xB883 | 131089 | 1049 | 99.8% | 100.00% |
| 22 | NR5G MAC DCI Info | 0xB885 | 131084 | 1049 | 100.0% | 100.00% |
| 23 | NR5G MAC DL TB Report | 0xB886 | 131075 | 678 | 100.0% | 100.00% |
| 24 | NR5G MAC DL TB Report | 0xB886 | 131077 | 322 | 99.7% | 99.82% |
| 25 | NR5G MAC DL TB Report | 0xB886 | 196610 | 1006 | 100.0% | 100.00% |
| 26 | NR5G MAC PDSCH Status | 0xB887 | 131077 | 1000 | 100.0% | 100.00% |
| 27 | NR5G MAC PDSCH Stats | 0xB888 | 131074 | 1000 | 100.0% | 100.00% |
| 28 | NR5G MAC RACH Trigger | 0xB889 | 131073 | 121 | 100.0% | 100.00% |
| 29 | NR5G MAC RACH Attempt | 0xB88A | 131079 | 13 | 100.0% | 100.00% |
| 30 | NR5G MAC RACH Attempt | 0xB88A | 131081 | 118 | 100.0% | 100.00% |
| 31 | NR5G MAC CDRX Events Info | 0xB890 | 131074 | 1036 | 100.0% | 100.00% |
| 32 | NR5G MAC CDRX Events Info | 0xB890 | 196613 | 1000 | 99.9% | 99.99% |
| 33 | NR5G MAC UCI Payload Information | 0xB896 | 131072 | 1000 | 100.0% | 100.00% |
| 34 | NR5G MAC UCI Information | 0xB89B | 131074 | 1000 | 100.0% | 100.00% |
| 35 | NR5G MAC Flow Control | 0xB89C | 196608 | 4 | 75.0% | 98.08% |
| 36 | NR5G MAC CSF Report | 0xB8A7 | 131075 | 1057 | 100.0% | 100.00% |
| 37 | NR5G LL1 FW Serving FTL | 0xB8DD | 131080 | 1057 | 100.0% | 100.00% |
| 38 | NR5G ML1 Searcher Conn Eval | 0xB96F | 131073 | 8 | 87.5% | 98.81% |
| 39 | NR5G ML1 Searcher Measurement Database Update Ext | 0xB97F | 131079 | 1000 | 100.0% | 100.00% |
| 40 | NR5G ML1 Searcher Measurement Database Update Ext | 0xB97F | 131080 | 1057 | 100.0% | 100.00% |
| 41 | NR5G ML1 AFC Services | 0xB992 | 131074 | 1000 | 100.0% | 100.00% |

---
