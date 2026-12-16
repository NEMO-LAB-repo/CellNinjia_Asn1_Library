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
| 37 | LTE MAC DL Transport Block | 0xB063 | 49 (2026-12-14) |
| 38 | LTE MAC DL Transport Block | 0xB063 | 50 (2026-12-14) |
| 39 | LTE RLC DL AM All PDU | 0xB082 | 48 (2026-12-14) |
| 40 | LTE RLC UL AM All PDU | 0xB092 | 1 (2026-12-14) |
| 41 | LTE RLC UL AM All PDU | 0xB092 | 56 (2026-12-14) |
| 42 | LTE RRC Serving Cell Info | 0xB0C2 | 3 (2026-12-14) |
| 43 | LTE LL1 PDCCH Decoding Results | 0xB130 | 163 (2026-12-14) |
| 44 | LTE LL1 PUCCH CSF Log | 0xB14D | 162 (2026-12-14) |
| 45 | LTE LL1 PUCCH CSF Log | 0xB14D | 163 (2026-12-14) |
| 46 | LTE LL1 PUSCH CSF | 0xB14E | 163 (2026-12-14) |
| 47 | LTE ML1 Serving Cell Meas Response | 0xB193 | 1 (2026-12-14) |
| 48 | LTE ML1 Connected Mode Neighbor Meas Req/Resp | 0xB195 | 1 (2026-12-14) |
| 49 | LTE MAC RACH Trigger | 0xB061 | 1 (2026-12-14) |
| 50 | LTE MAC RACH Attempt | 0xB062 | 1 (2026-12-14) |
| 51 | LTE MAC UL Tx Statistics | 0xB067 | 1 (2026-12-14) |
| 52 | LTE RLC DL Config Log packet | 0xB081 | 49 (2026-12-14) |
| 53 | LTE RLC DL Config Log packet | 0xB081 | 50 (2026-12-14) |
| 54 | LTE RLC DL Statistics | 0xB087 | 49 (2026-12-14) |
| 55 | LTE RLC DL Statistics | 0xB087 | 50 (2026-12-14) |
| 56 | LTE RLC UL Config Log packet | 0xB091 | 1 (2026-12-14) |
| 57 | LTE RLC UL Config Log packet | 0xB091 | 59 (2026-12-14) |
| 58 | LTE RLC UL Statistics | 0xB097 | 1 (2026-12-14) |
| 59 | LTE RLC UL Statistics | 0xB097 | 56 (2026-12-14) |
| 60 | LTE PDCP DL Statistics | 0xB0A4 | 51 (2026-12-14) |
| 61 | LTE PDCP DL Statistics | 0xB0A4 | 52 (2026-12-14) |
| 62 | LTE PDCP UL Data PDU | 0xB0B1 | 59 (2026-12-14) |
| 63 | LTE PDCP UL Ctrl PDU | 0xB0B2 | 56 (2026-12-15) |
| 64 | LTE PDCP UL Statistics | 0xB0B4 | 1 (2026-12-15) |
| 65 | LTE PDCP UL Statistics | 0xB0B4 | 59 (2026-12-15) |
| 66 | LTE PDCP UL SRB Integrity Data PDU | 0xB0B5 | 1 (2026-12-15) |
| 67 | LTE PDCP UL SRB Integrity Data PDU | 0xB0B5 | 56 (2026-12-15) |
| 68 | LTE LL1 PDSCH Demapper Configuration | 0xB126 | 144 (2026-12-15) |
| 69 | LTE LL1 PDSCH Demapper Configuration | 0xB126 | 163 (2026-12-15) |
| 70 | LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results | 0xB179 | 4 (2026-12-15) |
| 71 | LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results | 0xB179 | 56 (2026-12-15) |
| 72 | LTE ML1 PUSCH Power Control | 0xB16E | 48 (2026-12-15) |
| 73 | LTE Grant Manager Dedicated Configuration | 0xB165 | 5 (2026-12-15) |
| 74 | LTE Grant Manager Common Configuration | 0xB164 | 40 (2026-12-15) |
| 75 | LTE Downlink Common Configuration | 0xB160 | 2 (2026-12-15) |
| 76 | LTE Uplink Dedicated Configuration | 0xB163 | 3 (2026-12-15) |
| 77 | LTE ML1 Coex State Info | 0xB1B9 | 2 (2026-12-15) |
| 78 | LTE ML1 Inter Frequency Log | 0xB19E | 2 (2026-12-15) |
| 79 | LTE ML1 Idle Neighbor Cell Measurement Req/Resp | 0xB192 | 1 (2026-12-15) |
| 80 | LTE ML1 Idle IRAT Measurement Request | 0xB187 | 1 (2026-12-15) |
| 81 | LTE NAS EMM State | 0xB0EE | 2 (2026-12-15) |
| 82 | LTE PDCP DL SRB Integrity Data PDU | 0xB0A5 | 1 (2026-12-15) |
| 83 | LTE PDCP UL Config | 0xB0B0 | 1 (2026-12-15) |
| 84 | LTE PDCP UL Cipher Data PDU | 0xB0B3 | 1 (2026-12-15) |
| 85 | LTE RRC MIB Message Log Packet | 0xB0C1 | 2 (2026-12-15) |
| 86 | LTE NAS ESM Plain OTA Incoming Message | 0xB0E2 | 1 (2026-12-15) |
| 87 | LTE NAS ESM Plain OTA Outgoing Message | 0xB0E3 | 1 (2026-12-15) |
| 88 | LTE NAS ESM Bearer Context Info | 0xB0E5 | 1 (2026-12-15) |
| 89 | LTE NAS EMM Plain OTA Incoming Message | 0xB0EC | 1 (2026-12-15) |
| 90 | LTE NAS EMM Plain OTA Outgoing Message | 0xB0ED | 1 (2026-12-15) |
| 91 | LTE RLC UL AM Control PDU | 0xB093 | 56 (2026-12-15) |
| 92 | LTE NAS ESM Security Protected Outgoing Msg | 0xB0E1 | 1 (2026-12-15) |
| 93 | LTE NAS ESM Bearer Context State | 0xB0E4 | 1 (2026-12-15) |
| 94 | LTE NAS EMM Security Protected Incoming Msg | 0xB0EA | 1 (2026-12-15) |
| 95 | LTE NAS EMM Security Protected Outgoing Msg | 0xB0EB | 1 (2026-12-15) |
| 96 | LTE ML1 SRS Power Control Report | 0xB171 | 24 (2026-12-15) |
| 97 | LTE ML1 GSM Measurements | 0xB19D | 1 (2026-12-15) |
| 98 | LTE ML1 TDD Configuration | 0xB1B0 | 1 (2026-12-15) |
| 99 | LTE ML1 IRAT NR Meas Results | 0xB1F5 | 1 (2026-12-15) |
| 100 | LTE MAC Configuration | 0xB060 | 1 (2026-12-15, MobileInsight port) |
| 101 | LTE MAC UL Buffer Status Internal | 0xB066 | 1 (2026-12-15, MobileInsight port) |
| 102 | LTE PDCP DL Config | 0xB0A0 | 1 (2026-12-15, MobileInsight port) |
| 103 | LTE PDCP DL Ctrl PDU | 0xB0A2 | 1 (2026-12-15, MobileInsight port) |
| 104 | LTE PDCP DL Cipher Data PDU | 0xB0A3 | 1 (2026-12-15, MobileInsight port) |
| 105 | LTE PHY Serving Cell COM Loop | 0xB121 | 22 (2026-12-15, MobileInsight port) |
| 106 | LTE PHY Serving Cell COM Loop | 0xB121 | 41 (2026-12-15, MobileInsight port) |
| 107 | LTE PHY PDSCH Decoding Result | 0xB132 | 24 (2026-12-15, MobileInsight port) |
| 108 | LTE PHY PDSCH Decoding Result | 0xB132 | 27 (2026-12-15, MobileInsight port) |
| 109 | LTE PHY PDSCH Decoding Result | 0xB132 | 44 (2026-12-15, MobileInsight port) |
| 110 | LTE PHY PDSCH Decoding Result | 0xB132 | 105 (2026-12-15, MobileInsight port) |
| 111 | LTE PHY PDSCH Decoding Result | 0xB132 | 106 (2026-12-15, MobileInsight port) |
| 112 | LTE PHY PDSCH Decoding Result | 0xB132 | 124 (2026-12-15, MobileInsight port) |
| 113 | LTE PHY PDSCH Decoding Result | 0xB132 | 125 (2026-12-15, MobileInsight port) |
| 114 | LTE PHY PDSCH Decoding Result | 0xB132 | 126 (2026-12-15, MobileInsight port) |
| 115 | LTE PHY PDSCH Decoding Result | 0xB132 | 143 (2026-12-15, MobileInsight port) |
| 116 | LTE PHY PUCCH Tx Report | 0xB13C | 21 (2026-12-15, MobileInsight port) |
| 117 | LTE PHY PUCCH Tx Report | 0xB13C | 22 (2026-12-15, MobileInsight port) |
| 118 | LTE PHY PUCCH Tx Report | 0xB13C | 43 (2026-12-15, MobileInsight port) |
| 119 | LTE PHY PUCCH Tx Report | 0xB13C | 101 (2026-12-15, MobileInsight port) |
| 120 | LTE PHY PUCCH Tx Report | 0xB13C | 121 (2026-12-15, MobileInsight port) |
| 121 | LTE PHY PUCCH Tx Report | 0xB13C | 142 (2026-12-15, MobileInsight port) |
| 122 | LTE PDCCH PHICH Indication Report | 0xB16B | 5 (2026-12-15, MobileInsight port) |
| 123 | LTE PDCCH PHICH Indication Report | 0xB16B | 25 (2026-12-15, MobileInsight port) |
| 124 | LTE PDCCH PHICH Indication Report | 0xB16B | 33 (2026-12-15, MobileInsight port) |
| 125 | LTE PDCCH PHICH Indication Report | 0xB16B | 34 (2026-12-15, MobileInsight port) |
| 126 | LTE PDCCH PHICH Indication Report | 0xB16B | 42 (2026-12-15, MobileInsight port) |
| 127 | LTE PUCCH Power Control | 0xB16F | 4 (2026-12-15, MobileInsight port) |
| 128 | LTE PUCCH Power Control | 0xB16F | 24 (2026-12-15, MobileInsight port) |
| 129 | LTE PHY CDMA MEAS | 0xB185 | 1 (2026-12-15, MobileInsight port) |
| 130 | LTE PHY IRAT MDB | 0xB188 | 1 (2026-12-15, MobileInsight port) |
| 131 | LTE PHY RLM Report | 0xB18A | 1 (2026-12-15, MobileInsight port) |
| 132 | LTE PHY System Scan Results | 0xB18E | 2 (2026-12-15, MobileInsight port) |
| 133 | LTE PHY System Scan Results | 0xB18E | 32 (2026-12-15, MobileInsight port) |
| 134 | LTE PHY CDRX Events Info | 0xB198 | 1 (2026-12-15, MobileInsight port) |
| 135 | LTE PHY CDRX Events Info | 0xB198 | 2 (2026-12-15, MobileInsight port) |
| 136 | LTE PHY BPLMN Cell Request | 0xB1A1 | 4 (2026-12-15, MobileInsight port) |
| 137 | LTE PHY BPLMN Cell Confirm | 0xB1A2 | 4 (2026-12-15, MobileInsight port) |
| 138 | LTE NB1 Random Access Request Report | 0xB240 | any — raw only (2026-12-15) |
| 139 | LTE NB1 Random Access Response Report | 0xB241 | any — raw only (2026-12-15) |
| 140 | LTE NB1 UE Identification Message Report | 0xB242 | any — raw only (2026-12-15) |
| 141 | LTE NB1 Contention Resolution Message Report | 0xB243 | any — raw only (2026-12-15) |
| 142 | LTE NB1 ML1 GM DCI Info | 0xB244 | 3 (2026-12-15, MobileInsight port) |
| 143 | LTE NB1 ML1 GM TX Report | 0xB245 | 2 (2026-12-15, MobileInsight port) |
| 144 | LTE NB1 ML1 GM PDSCH STAT Ind | 0xB246 | 2 (2026-12-15, MobileInsight port) |
| 145 | LTE NB1 ML1 CDRX Events Info | 0xB248 | any — raw only (2026-12-15) |
| 146 | LTE NB1 ML1 Sum Sys Info | 0xB24B | 1 (2026-12-15, MobileInsight port) |
| 147 | LTE NB1 ML1 Cell Resel | 0xB24C | 4 (2026-12-15, MobileInsight port) |
| 148 | LTE NB1 ML1 Serv Cell Meas Response | 0xB24D | any — raw only (2026-12-15) |
| 149 | LTE NB1 NBR Cell Meas | 0xB24E | any — raw only (2026-12-15) |
| 150 | LTE NB1 ML1 Search PBCH Decode | 0xB250 | 1 (2026-12-15, MobileInsight port) |
| 151 | LTE NB1 ML1 DLM Decode Page | 0xB251 | any — raw only (2026-12-15) |

The 2026-12-14 messages (rows 37-48) are decoded by `NVD_<code>_v<version>_cb_dcall.c` (ASN.1 `NVD_<code>_v<version>.asn1`;
B063 v50 shares `NVD_B063_v49_cb_dcall.c`) and dispatched from the `S_D_V_decode` switch in `host.c` with the 1-byte LTE
version, bounded by the end of the packet. Log code indexes 128-136. On held-out captures (whole log files left out of
training) every version matches the QXDM text field by field (100%). Fields that never change in the samples, and so are
not verified, are listed in `new_version_decoders/lte9_new_messages_20261214/fix_report.md` together with the specs,
generator, hand-written decoders, verification scripts and the backup of the replaced files.

Rows 49-57 (second 2026-12-14 batch, log code indexes 137-142) are generated the same way and dispatched from the
`S_D_V_decode` switch with the 1-byte LTE version. Held-out captures: 100% field match against the QXDM text except
B062 (51/53; one Rach result value never seen in training). Several QXDM renderings of B061/B062 exist in the logs;
the mapping used for the check, the unverified fields, specs and backups are in
`new_version_decoders/lte_batch2_20261214/` (`fix_report.md`).

Rows 58-62 (third 2026-12-14 batch, log code indexes 143-145) are generated the same way. Held-out captures: 100% field
match against the QXDM text for all five versions. B0B1 "Start PDCP Count" is not a field of the packet: QXDM prints
the PDCP Count of the first LSM record. Fields that are always 0 in the samples (not verified), specs, verification
scripts and backups are in `new_version_decoders/lte_batch3_20261214/` (`fix_report.md`).

Rows 63-69 (2026-12-15 batch, log code indexes 146-149) are generated the same way. Held-out captures: 100% field
match against the QXDM text for B0B4, B0B5 and B126. B0B2 v56 occurs only once in all the logs: that packet matches,
but its NR PDCP STATUS PDU is printed as raw hex (QXDM's fmc / Ack bits breakdown is not reproduced). Details,
unverified fields, specs and backups are in `new_version_decoders/lte_batch4_20261215/` (`fix_report.md`).

Rows 70-76 (second 2026-12-15 batch, log code indexes 150-155) are generated the same way. Held-out captures: 100% field
match against the QXDM text. B160, B163, B164 and B165 are bit-packed configuration records with few distinct packets in
the logs (13, 24, 3 and 27); every field is decoded at its fixed bit position and printed even when its Present/Enable flag
is 0 (QXDM hides those), and fields whose value never changes in the logs are placed by field order only. Details,
unverified fields, specs and backups are in `new_version_decoders/lte_batch5_20261215/` (`fix_report.md`).

Rows 77-90 (third 2026-12-15 batch, log code indexes 156-169): the 10 fixed-layout messages are generated the same way.
The 4 NAS plain OTA messages (0xB0E2/B0E3/B0EC/B0ED) share one hand-written decoder, `NVD_NAS_EPS_cb_dcall.c`
(ASN.1 module `NVD_NAS_EPS.asn1`): it walks the NAS message as TS 24.301 defines it (EMM / ESM header, security
header, SERVICE REQUEST, mandatory IEs per message type, then optional IEs by IEI) and prints each IE with its own
ASN.1 type; IEs and message types without a breakdown are printed as raw octets.  100% field match against the QXDM
text on all 3,664 captured packets.  Details, unverified fields, specs and backups are in
`new_version_decoders/lte_batch6_20261215/` (`fix_report.md`).

Rows 91-99 (fourth 2026-12-15 batch, log code indexes 170-178) are messages that are not in the original 99-message
LTE list but occur in the captured logs.  B0E4, B171, B19D, B1B0 and B1F5 are generated; 0xB093 is hand-written
(`NVD_B093_v56_cb_dcall.c`, RLC STATUS PDU bit parsing like 0xB092); the security protected NAS packets
0xB0E1/B0EA/B0EB are added to `NVD_NAS_EPS_cb_dcall.c` (raw NAS octets as QXDM shows them, plus the security header
and the inner EMM message when it is not ciphered).  100% field match against the QXDM text on all 1,325 captured
packets.  Details are in `new_version_decoders/lte_batch7_20261215/` (`fix_report.md`).

Rows 100-151 (fifth 2026-12-15 batch, log code indexes 179-209) are the last 31 messages of the 99-message LTE list.
None of them occurs in our captured logs, so there is no QXDM text to learn from or check against. The 23 decoded
messages (44 versions) are ported from the MobileInsight 6.0.0 C decoders
(`mobileinsight-core-6.0.0/dm_collector_c/`: `log_packet.cpp` and the per-message headers such as
`lte_phy_pdsch_decoding_result.h`): each version is written as a spec and
generated like the earlier batches (`NVD_<code>_v<version>.asn1` / `_cb_dcall.c`), dispatched from `S_D_V_decode` with
the 1-byte LTE version, and bounded by the end of the packet. Field names and value texts follow MobileInsight.
Verification: MobileInsight 6.0.0 itself was built and run on random packets generated from each layout (500 per version
per seed, 2 seeds) and on the real packets in its sample logs; the compiled decoders match its output on 100% of the field
values. B0A3 additionally prints the logged PDU bytes, which MobileInsight drops. The few places where MobileInsight's
output is itself wrong are listed in the report. The 8 NB1 rows marked "raw only" (B240, B241, B242, B243, B248, B24D,
B24E, B251) have no MobileInsight decoder; `NVD_<code>_v0` prints the version byte and the rest of the payload as hex
for any version. Details are in `new_version_decoders/lte_batch8_20261215/` (`fix_report.md`).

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
