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
| 25 | LTE ML1 DCI Information Report | 0xB16C | 48 |
| 26 | LTE MAC UL Transport Block | 0xB064 | 1 |
| 27 | LTE LL1 PUSCH Tx Report | 0xB139 | 161 |
| 28 | LTE PDCP DL Data PDU | 0xB0A1 | 55 |
| 29 | LTE LL1 Serving Cell Measurement Results | 0xB116 | 22 |
| 30 | LTE ML1 DCI Information Report | 0xB16C | 50 |
| 31 | LTE ML1 GM TX Report | 0xB16D | 51 |
| 32 | LTE ML1 PDSCH Stat Indication | 0xB173 | 50 |
| 33 | LTE ML1 AdvRx IC Cell List | 0xB18F | 57 |
| 34 | LTE ML1 Cell Measurement Results | 0xB196 | 42 |
| 35 | LTE ML1 Common DC Offset | 0xB1B2 | 50 |
| 36 | LTE RRC OTA Packet | 0xB0C0 | packet v30 header |
| 37 | LTE MAC DL Transport Block | 0xB063 | 49 |
| 38 | LTE MAC DL Transport Block | 0xB063 | 50 |
| 39 | LTE RLC DL AM All PDU | 0xB082 | 48 |
| 40 | LTE RLC UL AM All PDU | 0xB092 | 1 |
| 41 | LTE RLC UL AM All PDU | 0xB092 | 56 |
| 42 | LTE RRC Serving Cell Info | 0xB0C2 | 3 |
| 43 | LTE LL1 PDCCH Decoding Results | 0xB130 | 163 |
| 44 | LTE LL1 PUCCH CSF Log | 0xB14D | 162 |
| 45 | LTE LL1 PUCCH CSF Log | 0xB14D | 163 |
| 46 | LTE LL1 PUSCH CSF | 0xB14E | 163 |
| 47 | LTE ML1 Serving Cell Meas Response | 0xB193 | 1 |
| 48 | LTE ML1 Connected Mode Neighbor Meas Req/Resp | 0xB195 | 1 |
| 49 | LTE MAC RACH Trigger | 0xB061 | 1 |
| 50 | LTE MAC RACH Attempt | 0xB062 | 1 |
| 51 | LTE MAC UL Tx Statistics | 0xB067 | 1 |
| 52 | LTE RLC DL Config Log packet | 0xB081 | 49 |
| 53 | LTE RLC DL Config Log packet | 0xB081 | 50 |
| 54 | LTE RLC DL Statistics | 0xB087 | 49 |
| 55 | LTE RLC DL Statistics | 0xB087 | 50 |
| 56 | LTE RLC UL Config Log packet | 0xB091 | 1 |
| 57 | LTE RLC UL Config Log packet | 0xB091 | 59 |
| 58 | LTE RLC UL Statistics | 0xB097 | 1 |
| 59 | LTE RLC UL Statistics | 0xB097 | 56 |
| 60 | LTE PDCP DL Statistics | 0xB0A4 | 51 |
| 61 | LTE PDCP DL Statistics | 0xB0A4 | 52 |
| 62 | LTE PDCP UL Data PDU | 0xB0B1 | 59 |
| 63 | LTE PDCP UL Ctrl PDU | 0xB0B2 | 56 |
| 64 | LTE PDCP UL Statistics | 0xB0B4 | 1 |
| 65 | LTE PDCP UL Statistics | 0xB0B4 | 59 |
| 66 | LTE PDCP UL SRB Integrity Data PDU | 0xB0B5 | 1 |
| 67 | LTE PDCP UL SRB Integrity Data PDU | 0xB0B5 | 56 |
| 68 | LTE LL1 PDSCH Demapper Configuration | 0xB126 | 144 |
| 69 | LTE LL1 PDSCH Demapper Configuration | 0xB126 | 163 |
| 70 | LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results | 0xB179 | 4 |
| 71 | LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results | 0xB179 | 56 |
| 72 | LTE ML1 PUSCH Power Control | 0xB16E | 48 |
| 73 | LTE Grant Manager Dedicated Configuration | 0xB165 | 5 |
| 74 | LTE Grant Manager Common Configuration | 0xB164 | 40 |
| 75 | LTE Downlink Common Configuration | 0xB160 | 2 |
| 76 | LTE Uplink Dedicated Configuration | 0xB163 | 3 |
| 77 | LTE ML1 Coex State Info | 0xB1B9 | 2 |
| 78 | LTE ML1 Inter Frequency Log | 0xB19E | 2 |
| 79 | LTE ML1 Idle Neighbor Cell Measurement Req/Resp | 0xB192 | 1 |
| 80 | LTE ML1 Idle IRAT Measurement Request | 0xB187 | 1 |
| 81 | LTE NAS EMM State | 0xB0EE | 2 |
| 82 | LTE PDCP DL SRB Integrity Data PDU | 0xB0A5 | 1 |
| 83 | LTE PDCP UL Config | 0xB0B0 | 1 |
| 84 | LTE PDCP UL Cipher Data PDU | 0xB0B3 | 1 |
| 85 | LTE RRC MIB Message Log Packet | 0xB0C1 | 2 |
| 86 | LTE NAS ESM Plain OTA Incoming Message | 0xB0E2 | 1 |
| 87 | LTE NAS ESM Plain OTA Outgoing Message | 0xB0E3 | 1 |
| 88 | LTE NAS ESM Bearer Context Info | 0xB0E5 | 1 |
| 89 | LTE NAS EMM Plain OTA Incoming Message | 0xB0EC | 1 |
| 90 | LTE NAS EMM Plain OTA Outgoing Message | 0xB0ED | 1 |
| 91 | LTE RLC UL AM Control PDU | 0xB093 | 56 |
| 92 | LTE NAS ESM Security Protected Outgoing Msg | 0xB0E1 | 1 |
| 93 | LTE NAS ESM Bearer Context State | 0xB0E4 | 1 |
| 94 | LTE NAS EMM Security Protected Incoming Msg | 0xB0EA | 1 |
| 95 | LTE NAS EMM Security Protected Outgoing Msg | 0xB0EB | 1 |
| 96 | LTE ML1 SRS Power Control Report | 0xB171 | 24 |
| 97 | LTE ML1 GSM Measurements | 0xB19D | 1 |
| 98 | LTE ML1 TDD Configuration | 0xB1B0 | 1 |
| 99 | LTE ML1 IRAT NR Meas Results | 0xB1F5 | 1 |
| 100 | LTE MAC Configuration | 0xB060 | 1 |
| 101 | LTE MAC UL Buffer Status Internal | 0xB066 | 1 |
| 102 | LTE PDCP DL Config | 0xB0A0 | 1 |
| 103 | LTE PDCP DL Ctrl PDU | 0xB0A2 | 1 |
| 104 | LTE PDCP DL Cipher Data PDU | 0xB0A3 | 1 |
| 105 | LTE PHY Serving Cell COM Loop | 0xB121 | 22 |
| 106 | LTE PHY Serving Cell COM Loop | 0xB121 | 41 |
| 107 | LTE PHY PDSCH Decoding Result | 0xB132 | 24 |
| 108 | LTE PHY PDSCH Decoding Result | 0xB132 | 27 |
| 109 | LTE PHY PDSCH Decoding Result | 0xB132 | 44 |
| 110 | LTE PHY PDSCH Decoding Result | 0xB132 | 105 |
| 111 | LTE PHY PDSCH Decoding Result | 0xB132 | 106 |
| 112 | LTE PHY PDSCH Decoding Result | 0xB132 | 124 |
| 113 | LTE PHY PDSCH Decoding Result | 0xB132 | 125 |
| 114 | LTE PHY PDSCH Decoding Result | 0xB132 | 126 |
| 115 | LTE PHY PDSCH Decoding Result | 0xB132 | 143 |
| 116 | LTE PHY PUCCH Tx Report | 0xB13C | 21 |
| 117 | LTE PHY PUCCH Tx Report | 0xB13C | 22 |
| 118 | LTE PHY PUCCH Tx Report | 0xB13C | 43 |
| 119 | LTE PHY PUCCH Tx Report | 0xB13C | 101 |
| 120 | LTE PHY PUCCH Tx Report | 0xB13C | 121 |
| 121 | LTE PHY PUCCH Tx Report | 0xB13C | 142 |
| 122 | LTE PDCCH PHICH Indication Report | 0xB16B | 5 |
| 123 | LTE PDCCH PHICH Indication Report | 0xB16B | 25 |
| 124 | LTE PDCCH PHICH Indication Report | 0xB16B | 33 |
| 125 | LTE PDCCH PHICH Indication Report | 0xB16B | 34 |
| 126 | LTE PDCCH PHICH Indication Report | 0xB16B | 42 |
| 127 | LTE PUCCH Power Control | 0xB16F | 4 |
| 128 | LTE PUCCH Power Control | 0xB16F | 24 |
| 129 | LTE PHY CDMA MEAS | 0xB185 | 1 |
| 130 | LTE PHY IRAT MDB | 0xB188 | 1 |
| 131 | LTE PHY RLM Report | 0xB18A | 1 |
| 132 | LTE PHY System Scan Results | 0xB18E | 2 |
| 133 | LTE PHY System Scan Results | 0xB18E | 32 |
| 134 | LTE PHY CDRX Events Info | 0xB198 | 1 |
| 135 | LTE PHY CDRX Events Info | 0xB198 | 2 |
| 136 | LTE PHY BPLMN Cell Request | 0xB1A1 | 4 |
| 137 | LTE PHY BPLMN Cell Confirm | 0xB1A2 | 4 |
| 142 | LTE NB1 ML1 GM DCI Info | 0xB244 | 3 |
| 143 | LTE NB1 ML1 GM TX Report | 0xB245 | 2 |
| 144 | LTE NB1 ML1 GM PDSCH STAT Ind | 0xB246 | 2 |
| 146 | LTE NB1 ML1 Sum Sys Info | 0xB24B | 1 |
| 147 | LTE NB1 ML1 Cell Resel | 0xB24C | 4 |
| 150 | LTE NB1 ML1 Search PBCH Decode | 0xB250 | 1 |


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