#include "host.h"
#include <limits.h>
#include <setjmp.h>
#include "change_byte_sequence.h"
#include "decode_fail.h"
#include "nvd_glue.h"

long get_file_size(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (!file)
    {
        return -1; 
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);

    return size;
}

int get_item_id(int type_id) 
{
    const int ITEM_ID_MASK = 0x00000FFF;
    return type_id & ITEM_ID_MASK;
}

int get_equip_id(int type_id) 
{
    const int EQUIP_ID_MASK = 0x0000F000;
    return (type_id & EQUIP_ID_MASK) >> 12;
}

int map_index_logcode(int log_index)
{
    switch (log_index) 
    {
        case 1:
            return 0xB801;
        case 2:
            return 0xB80C;
        case 3:
            return 0xB814;
        case 4:
            return 0xB815;
        case 5:
            return 0xB822;
        case 6:
            return 0xB823;
        case 7:
            return 0xB825;
        case 8:
            return 0xB826;
        case 9:
            return 0xB840;
        case 10:
            return 0xB842;
        case 11:
            return 0xB84B;
        case 12:
            return 0xB84D;
        case 13:
            return 0xB84E;
        case 14:
            return 0xB857;
        case 15:
            return 0xB860;
        case 16:
            return 0xB861;
        case 17:
            return 0xB868;
        case 18:
            return 0xB871;
        case 19:
            return 0xB872;
        case 20:
            return 0xB873;
        case 21:
            return 0xB881;
        case 22:
            return 0xB885;
        case 23:
            return 0xB886;
        case 24:
            return 0xB887;
        case 25:
            return 0xB888;
        case 26:
            return 0xB889;
        case 27:
            return 0xB890;
        case 28:
            return 0xB89B;
        case 29:
            return 0xB89C;
        case 30:
            return 0xB8A7;
        case 31:
            return 0xB97F;
        case 32:
            return 0xB821;
        case 33:
            return 0xB88A;
        case 34:
            return 0xB896;
        case 35:
            return 0xB96F;
        case 36:
            return 0xB869;
        case 37:
            return 0xB98F;
        case 38:
            return 0xB8DD;
        case 39:
            return 0xB9BF;
        case 40:
            return 0xB870;
        case 41:
            return 0xB8C9;
        case 42:
            return 0xB883;
        case 99: // NAS now, suspend here
            return 0xB800;
        case 100: // NAS now, suspend here
            return 0xB80A;
        case 101:
            return 0xB0C0;
        case 102:
            return 0xB16C;
        case 103:
            return 0xB064;
        case 104:
            return 0xB083;
        case 105:
            return 0xB0A1;
        case 106:
            return 0xB0B6;
        case 107:
            return 0xB0CD;
        case 108:
            return 0xB116;
        case 109:
            return 0xB12A;
        case 110:
            return 0xB144;
        case 111:
            return 0xB167;
        case 112:
            return 0xB168;
        case 113:
            return 0xB169;
        case 114:
            return 0xB16A;
        case 115:
            return 0xB16D;
        case 116:
            return 0xB173;
        case 117:
            return 0xB17A;
        case 118:
            return 0xB17D;
        case 119:
            return 0xB17F;
        case 120:
            return 0xB181;
        case 121:
            return 0xB184;
        case 122:
            return 0xB18F;
        case 123:
            return 0xB196;
        case 124:
            return 0xB197;
        case 125:
            return 0xB1B2;
        case 126:
            return 0xB139;
        case 127:
            return 0xB992;
        case 128:
            return 0xB063;
        case 129:
            return 0xB082;
        case 130:
            return 0xB092;
        case 131:
            return 0xB0C2;
        case 132:
            return 0xB130;
        case 133:
            return 0xB14D;
        case 134:
            return 0xB14E;
        case 135:
            return 0xB193;
        case 136:
            return 0xB195;
        case 137:
            return 0xB061;
        case 138:
            return 0xB062;
        case 139:
            return 0xB067;
        case 140:
            return 0xB081;
        case 141:
            return 0xB087;
        case 142:
            return 0xB091;
        case 143:
            return 0xB097;
        case 144:
            return 0xB0A4;
        case 145:
            return 0xB0B1;
        case 146:
            return 0xB0B2;
        case 147:
            return 0xB0B4;
        case 148:
            return 0xB0B5;
        case 149:
            return 0xB126;
        case 150:
            return 0xB179;
        case 151:
            return 0xB16E;
        case 152:
            return 0xB165;
        case 153:
            return 0xB164;
        case 154:
            return 0xB160;
        case 155:
            return 0xB163;
        case 156:
            return 0xB1B9;
        case 157:
            return 0xB19E;
        case 158:
            return 0xB192;
        case 159:
            return 0xB187;
        case 160:
            return 0xB0EE;
        case 161:
            return 0xB0A5;
        case 162:
            return 0xB0B0;
        case 163:
            return 0xB0B3;
        case 164:
            return 0xB0C1;
        case 165:
            return 0xB0E2;
        case 166:
            return 0xB0E3;
        case 167:
            return 0xB0E5;
        case 168:
            return 0xB0EC;
        case 169:
            return 0xB0ED;
        case 170:
            return 0xB093;
        case 171:
            return 0xB0E1;
        case 172:
            return 0xB0E4;
        case 173:
            return 0xB0EA;
        case 174:
            return 0xB0EB;
        case 175:
            return 0xB171;
        case 176:
            return 0xB19D;
        case 177:
            return 0xB1B0;
        case 178:
            return 0xB1F5;
        case 179:
            return 0xB060;
        case 180:
            return 0xB066;
        case 181:
            return 0xB0A0;
        case 182:
            return 0xB0A2;
        case 183:
            return 0xB0A3;
        case 184:
            return 0xB121;
        case 185:
            return 0xB132;
        case 186:
            return 0xB13C;
        case 187:
            return 0xB16B;
        case 188:
            return 0xB16F;
        case 189:
            return 0xB185;
        case 190:
            return 0xB188;
        case 191:
            return 0xB18A;
        case 192:
            return 0xB18E;
        case 193:
            return 0xB198;
        case 194:
            return 0xB1A1;
        case 195:
            return 0xB1A2;
        case 196:
            return 0xB240;
        case 197:
            return 0xB241;
        case 198:
            return 0xB242;
        case 199:
            return 0xB243;
        case 200:
            return 0xB244;
        case 201:
            return 0xB245;
        case 202:
            return 0xB246;
        case 203:
            return 0xB248;
        case 204:
            return 0xB24B;
        case 205:
            return 0xB24C;
        case 206:
            return 0xB24D;
        case 207:
            return 0xB24E;
        case 208:
            return 0xB250;
        case 209:
            return 0xB251;
        default:
            return -1; // unknown msg type
    }

}

int map_logcode_index(int logcode)
{
    switch(logcode)
    {
        case 0xB801:
            return 1;
        case 0xB80C:
            return 2;
        case 0xB814:
            return 3;
        case 0xB815:
            return 4;
        case 0xB822:
            return 5;
        case 0xB823:
            return 6;
        case 0xB825:
            return 7;
        case 0xB826:
            return 8;
        case 0xB840:
            return 9;
        case 0xB842:
            return 10;
        case 0xB84B:
            return 11;
        case 0xB84D:
            return 12;
        case 0xB84E:
            return 13;
        case 0xB857:
            return 14;
        case 0xB860:
            return 15;
        case 0xB861:
            return 16;
        case 0xB868:
            return 17;
        case 0xB871:
            return 18;
        case 0xB872:
            return 19;
        case 0xB873:
            return 20;
        case 0xB881:
            return 21;
        case 0xB885:
            return 22;
        case 0xB886:
            return 23;
        case 0xB887:
            return 24;
        case 0xB888:
            return 25;
        case 0xB889:
            return 26;
        case 0xB890:
            return 27;
        case 0xB89B:
            return 28;
        case 0xB89C:
            return 29;
        case 0xB8A7:
            return 30;
        case 0xB97F:
            return 31;
        case 0xB821:
            return 32;
        case 0xB88A:
            return 33;
        case 0xB896:
            return 34;
        case 0xB96F:
            return 35;
        case 0xB869:
            return 36;
        case 0xB98F:
            return 37;
        case 0xB8DD:
            return 38;
        case 0xB9BF:
            return 39;
        case 0xB870:
            return 40;
        case 0xB8C9:
            return 41;
        case 0xB883:
            return 42;
        case 0xB800: // NAS now, suspend here
            return 99;
        case 0xB80A: // NAS now, suspend here
            return 100;
        case 0xB0C0:
            return 101;
        case 0xB16C:
            return 102;
        case 0xB064:
            return 103;
        case 0xB083:
            return 104;
        case 0xB0A1:
            return 105;
        case 0xB0B6:
            return 106;
        case 0xB0CD:
            return 107;
        case 0xB116:
            return 108;
        case 0xB12A:
            return 109;
        case 0xB144:
            return 110;
        case 0xB167:
            return 111;
        case 0xB168:
            return 112;
        case 0xB169:
            return 113;
        case 0xB16A:
            return 114;
        case 0xB16D:
            return 115;
        case 0xB173:
            return 116;
        case 0xB17A:
            return 117;
        case 0xB17D:
            return 118;
        case 0xB17F:
            return 119;
        case 0xB181:
            return 120;
        case 0xB184:
            return 121;
        case 0xB18F:
            return 122;
        case 0xB196:
            return 123;
        case 0xB197:
            return 124;
        case 0xB1B2:
            return 125;
        case 0xB139:
            return 126;
        case 0xB992:
            return 127;
        case 0xB063:
            return 128;
        case 0xB082:
            return 129;
        case 0xB092:
            return 130;
        case 0xB0C2:
            return 131;
        case 0xB130:
            return 132;
        case 0xB14D:
            return 133;
        case 0xB14E:
            return 134;
        case 0xB193:
            return 135;
        case 0xB195:
            return 136;
        case 0xB061:
            return 137;
        case 0xB062:
            return 138;
        case 0xB067:
            return 139;
        case 0xB081:
            return 140;
        case 0xB087:
            return 141;
        case 0xB091:
            return 142;
        case 0xB097:
            return 143;
        case 0xB0A4:
            return 144;
        case 0xB0B1:
            return 145;
        case 0xB0B2:
            return 146;
        case 0xB0B4:
            return 147;
        case 0xB0B5:
            return 148;
        case 0xB126:
            return 149;
        case 0xB179:
            return 150;
        case 0xB16E:
            return 151;
        case 0xB165:
            return 152;
        case 0xB164:
            return 153;
        case 0xB160:
            return 154;
        case 0xB163:
            return 155;
        case 0xB1B9:
            return 156;
        case 0xB19E:
            return 157;
        case 0xB192:
            return 158;
        case 0xB187:
            return 159;
        case 0xB0EE:
            return 160;
        case 0xB0A5:
            return 161;
        case 0xB0B0:
            return 162;
        case 0xB0B3:
            return 163;
        case 0xB0C1:
            return 164;
        case 0xB0E2:
            return 165;
        case 0xB0E3:
            return 166;
        case 0xB0E5:
            return 167;
        case 0xB0EC:
            return 168;
        case 0xB0ED:
            return 169;
        case 0xB093:
            return 170;
        case 0xB0E1:
            return 171;
        case 0xB0E4:
            return 172;
        case 0xB0EA:
            return 173;
        case 0xB0EB:
            return 174;
        case 0xB171:
            return 175;
        case 0xB19D:
            return 176;
        case 0xB1B0:
            return 177;
        case 0xB1F5:
            return 178;
        case 0xB060:
            return 179;
        case 0xB066:
            return 180;
        case 0xB0A0:
            return 181;
        case 0xB0A2:
            return 182;
        case 0xB0A3:
            return 183;
        case 0xB121:
            return 184;
        case 0xB132:
            return 185;
        case 0xB13C:
            return 186;
        case 0xB16B:
            return 187;
        case 0xB16F:
            return 188;
        case 0xB185:
            return 189;
        case 0xB188:
            return 190;
        case 0xB18A:
            return 191;
        case 0xB18E:
            return 192;
        case 0xB198:
            return 193;
        case 0xB1A1:
            return 194;
        case 0xB1A2:
            return 195;
        case 0xB240:
            return 196;
        case 0xB241:
            return 197;
        case 0xB242:
            return 198;
        case 0xB243:
            return 199;
        case 0xB244:
            return 200;
        case 0xB245:
            return 201;
        case 0xB246:
            return 202;
        case 0xB248:
            return 203;
        case 0xB24B:
            return 204;
        case 0xB24C:
            return 205;
        case 0xB24D:
            return 206;
        case 0xB24E:
            return 207;
        case 0xB250:
            return 208;
        case 0xB251:
            return 209;
        default:
            return -1; // unknown logcode
    }
}

const char* map_index_msgtype(int index)
{
    switch (index) 
    {
        case 1:
            return "NR5G NAS SM5G Plain OTA Outgoing Msg";
        case 2:
            return "NR5G NAS MM5G State";
        case 3:
            return "NR5G NAS Plain Message Container";
        case 4:
            return "NR5G NAS MM5G NSSAI Info";
        case 5:
            return "NR5G RRC MIB Info";
        case 6:
            return "NR5G RRC Serving Cell Info";
        case 7:
            return "NR5G RRC Configuration Info";
        case 8:
            return "NR5G RRC Supported CA Combos";
        case 9:
            return "NR5G PDCP DL Data Pdu";
        case 10:
            return "NR5G PDCP DL Rbs Stats";
        case 11:
            return "NR5G L2 DL Config";
        case 12:
            return "NR5G RLC DL Stats";
        case 13:
            return "NR5G RLC DL Status PDU";
        case 14:
            return "NR5G L2 DL DATA PDU";
        case 15:
            return "NR5G PDCP UL Stats";
        case 16:
            return "NR5G PDCP UL Control Pdu";
        case 17:
            return "NR5G RLC UL Stats";
        case 18:
            return "NR5G L2 UL Config";
        case 19:
            return "NR5G L2 UL TB";
        case 20:
            return "NR5G L2 UL BSR";
        case 21:
            return "NR5G MAC UL TB Stats";
        case 22:
            return "NR5G MAC DCI Info";
        case 23:
            return "NR5G MAC DL TB Report";
        case 24:
            return "NR5G MAC PDSCH Status";
        case 25:
            return "NR5G MAC PDSCH Stats";
        case 26:
            return "NR5G MAC RACH Trigger";
        case 27:
            return "NR5G MAC CDRX Events Info";
        case 28:
            return "NR5G MAC UCI Information";
        case 29:
            return "NR5G MAC Flow Control";
        case 30:
            return "NR5G MAC CSF Report";
        case 31:
            return "NR5G ML1 Searcher Measurement Database Update Ext";
        case 32:
            return "NR5G RRC OTA Packet";
        case 33:
            return "NR5G MAC RACH Attempt";
        case 34:
            return "NR5G MAC UCI Payload Information";
        case 35:
            return "NR5G ML1 Searcher Conn Eval";
        case 36:
            return "NR5G RLC UL Status PDU";
        case 37:
            return "NR5G ML1 Antenna Switch Diversity";
        case 38:
            return "NR5G LL1 FW Serving FTL";
        case 39:
            return "NR5G ML1 Search HO Acq Confirm"; 
        case 40:
            return "NR5G L2 UL Data PDU";
        case 41:
            return "NR5G LL1 FW RX Control AGC";
        case 42:
            return "NR5G MAC UL Physical Channel Schedule Report";
        case 99: // NAS now, suspend here
            return "NR5G NAS SM5G"; // Placeholder for NAS msg
        case 100: // NAS now, suspend here
            return "NR5G NAS MM5G"; // Placeholder for NAS msg
        case 101:
            return "LTE RRC OTA Packet";
        case 102:
            return "LTE ML1 DCI Information Report";
        case 103:
            return "LTE MAC UL Transport Block";
        case 104:
            return "LTE RLC DL AM Control PDU";
        case 105:
            return "LTE PDCP DL Data PDU";
        case 106:
            return "LTE PDCP UL Delay Statistics";
        case 107:
            return "LTE RRC Supported CA Combos";
        case 108:
            return "LTE LL1 Serving Cell Measurement Results";
        case 109:
            return "LTE LL1 PCFICH Decoding Results";
        case 110:
            return "LTE LL1 RACH TX Report";
        case 111:
            return "LTE ML1 Random Access Request MSG1 Report";
        case 112:
            return "LTE ML1 Random Access Response MSG2 Report";
        case 113:
            return "LTE UE Identification Message MSG3 Report";
        case 114:
            return "LTE Contention Resolution Message MSG4 Report";
        case 115:
            return "LTE ML1 GM TX Report";
        case 116:
            return "LTE ML1 PDSCH Stat Indication";
        case 117:
            return "LTE ML1 S Criteria Check Procedure";
        case 118:
            return "LTE ML1 Idle Measurement Request";
        case 119:
            return "LTE ML1 Serving Cell Measurements And Evaluation";
        case 120:
            return "LTE ML1 Intra Frequency Cell Reselection Payload";
        case 121:
            return "LTE ML1 CA Metrics Log Packet";
        case 122:
            return "LTE ML1 AdvRx IC Cell List";
        case 123:
            return "LTE ML1 Cell Measurement Results";
        case 124:
            return "LTE ML1 Serving Cell Information";
        case 125:
            return "LTE ML1 Common DC Offset";
        case 126:
            return "LTE LL1 PUSCH Tx Report";
        case 127:
            return "NR5G ML1 AFC Services";
        case 128:
            return "LTE MAC DL Transport Block";
        case 129:
            return "LTE RLC DL AM All PDU";
        case 130:
            return "LTE RLC UL AM All PDU";
        case 131:
            return "LTE RRC Serving Cell Info";
        case 132:
            return "LTE LL1 PDCCH Decoding Results";
        case 133:
            return "LTE LL1 PUCCH CSF Log";
        case 134:
            return "LTE LL1 PUSCH CSF";
        case 135:
            return "LTE ML1 Serving Cell Meas Response";
        case 136:
            return "LTE ML1 Connected Mode Neighbor Meas Req/Resp";
        case 137:
            return "LTE MAC RACH Trigger";
        case 138:
            return "LTE MAC RACH Attempt";
        case 139:
            return "LTE MAC UL Tx Statistics";
        case 140:
            return "LTE RLC DL Config Log packet";
        case 141:
            return "LTE RLC DL Statistics";
        case 142:
            return "LTE RLC UL Config Log packet";
        case 143:
            return "LTE RLC UL Statistics";
        case 144:
            return "LTE PDCP DL Statistics";
        case 145:
            return "LTE PDCP UL Data PDU";
        case 146:
            return "LTE PDCP UL Ctrl PDU";
        case 147:
            return "LTE PDCP UL Statistics";
        case 148:
            return "LTE PDCP UL SRB Integrity Data PDU";
        case 149:
            return "LTE LL1 PDSCH Demapper Configuration";
        case 150:
            return "LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results";
        case 151:
            return "LTE ML1 PUSCH Power Control";
        case 152:
            return "LTE Grant Manager Dedicated Configuration";
        case 153:
            return "LTE Grant Manager Common Configuration";
        case 154:
            return "LTE Downlink Common Configuration";
        case 155:
            return "LTE Uplink Dedicated Configuration";
        case 156:
            return "LTE ML1 Coex State Info";
        case 157:
            return "LTE ML1 Inter Frequency Log";
        case 158:
            return "LTE ML1 Idle Neighbor Cell Measurement Req/Resp";
        case 159:
            return "LTE ML1 Idle IRAT Measurement Request";
        case 160:
            return "LTE NAS EMM State";
        case 161:
            return "LTE PDCP DL SRB Integrity Data PDU";
        case 162:
            return "LTE PDCP UL Config";
        case 163:
            return "LTE PDCP UL Cipher Data PDU";
        case 164:
            return "LTE RRC MIB Message Log Packet";
        case 165:
            return "LTE NAS ESM Plain OTA Incoming Message";
        case 166:
            return "LTE NAS ESM Plain OTA Outgoing Message";
        case 167:
            return "LTE NAS ESM Bearer Context Info";
        case 168:
            return "LTE NAS EMM Plain OTA Incoming Message";
        case 169:
            return "LTE NAS EMM Plain OTA Outgoing Message";
        case 170:
            return "LTE RLC UL AM Control PDU";
        case 171:
            return "LTE NAS ESM Security Protected Outgoing Msg";
        case 172:
            return "LTE NAS ESM Bearer Context State";
        case 173:
            return "LTE NAS EMM Security Protected Incoming Msg";
        case 174:
            return "LTE NAS EMM Security Protected Outgoing Msg";
        case 175:
            return "LTE ML1 SRS Power Control Report";
        case 176:
            return "LTE ML1 GSM Measurements";
        case 177:
            return "LTE ML1 TDD Configuration";
        case 178:
            return "LTE ML1 IRAT NR Meas Results";
        case 179:
            return "LTE MAC Configuration";
        case 180:
            return "LTE MAC UL Buffer Status Internal";
        case 181:
            return "LTE PDCP DL Config";
        case 182:
            return "LTE PDCP DL Ctrl PDU";
        case 183:
            return "LTE PDCP DL Cipher Data PDU";
        case 184:
            return "LTE PHY Serving Cell COM Loop";
        case 185:
            return "LTE PHY PDSCH Decoding Result";
        case 186:
            return "LTE PHY PUCCH Tx Report";
        case 187:
            return "LTE PDCCH PHICH Indication Report";
        case 188:
            return "LTE PUCCH Power Control";
        case 189:
            return "LTE PHY CDMA MEAS";
        case 190:
            return "LTE PHY IRAT MDB";
        case 191:
            return "LTE PHY RLM Report";
        case 192:
            return "LTE PHY System Scan Results";
        case 193:
            return "LTE PHY CDRX Events Info";
        case 194:
            return "LTE PHY BPLMN Cell Request";
        case 195:
            return "LTE PHY BPLMN Cell Confirm";
        case 196:
            return "LTE NB1 Random Access Request Report";
        case 197:
            return "LTE NB1 Random Access Response Report";
        case 198:
            return "LTE NB1 UE Identification Message Report";
        case 199:
            return "LTE NB1 Contention Resolution Message Report";
        case 200:
            return "LTE NB1 ML1 GM DCI Info";
        case 201:
            return "LTE NB1 ML1 GM TX Report";
        case 202:
            return "LTE NB1 ML1 GM PDSCH STAT Ind";
        case 203:
            return "LTE NB1 ML1 CDRX Events Info";
        case 204:
            return "LTE NB1 ML1 Sum Sys Info";
        case 205:
            return "LTE NB1 ML1 Cell Resel";
        case 206:
            return "LTE NB1 ML1 Serv Cell Meas Response";
        case 207:
            return "LTE NB1 NBR Cell Meas";
        case 208:
            return "LTE NB1 ML1 Search PBCH Decode";
        case 209:
            return "LTE NB1 ML1 DLM Decode Page";
        default:
            return NULL; // unknown msg type
    }
}

int map_msgtype_index(const char* msgtype)
{
    if (strcmp(msgtype, "NR5G NAS SM5G Plain OTA Outgoing Msg") == 0) return 1;
    if (strcmp(msgtype, "NR5G NAS MM5G State") == 0) return 2;
    if (strcmp(msgtype, "NR5G NAS Plain Message Container") == 0) return 3;
    if (strcmp(msgtype, "NR5G NAS MM5G NSSAI Info") == 0) return 4;
    if (strcmp(msgtype, "NR5G RRC MIB Info") == 0) return 5;
    if (strcmp(msgtype, "NR5G RRC Serving Cell Info") == 0) return 6;
    if (strcmp(msgtype, "NR5G RRC Configuration Info") == 0) return 7;
    if (strcmp(msgtype, "NR5G RRC Supported CA Combos") == 0) return 8;
    if (strcmp(msgtype, "NR5G PDCP DL Data Pdu") == 0) return 9;
    if (strcmp(msgtype, "NR5G PDCP DL Rbs Stats") == 0) return 10;
    if (strcmp(msgtype, "NR5G L2 DL Config") == 0) return 11;
    if (strcmp(msgtype, "NR5G RLC DL Stats") == 0) return 12;
    if (strcmp(msgtype, "NR5G RLC DL Status PDU") == 0) return 13;
    if (strcmp(msgtype, "NR5G L2 DL DATA PDU") == 0) return 14;
    if (strcmp(msgtype, "NR5G PDCP UL Stats") == 0) return 15;
    if (strcmp(msgtype, "NR5G PDCP UL Control Pdu") == 0) return 16;
    if (strcmp(msgtype, "NR5G RLC UL Stats") == 0) return 17;
    if (strcmp(msgtype, "NR5G L2 UL Config") == 0) return 18;
    if (strcmp(msgtype, "NR5G L2 UL TB") == 0) return 19;
    if (strcmp(msgtype, "NR5G L2 UL BSR") == 0) return 20;
    if (strcmp(msgtype, "NR5G MAC UL TB Stats") == 0) return 21;
    if (strcmp(msgtype, "NR5G MAC DCI Info") == 0) return 22;
    if (strcmp(msgtype, "NR5G MAC DL TB Report") == 0) return 23;
    if (strcmp(msgtype, "NR5G MAC PDSCH Status") == 0) return 24;
    if (strcmp(msgtype, "NR5G MAC PDSCH Stats") == 0) return 25;
    if (strcmp(msgtype, "NR5G MAC RACH Trigger") == 0) return 26;
    if (strcmp(msgtype, "NR5G MAC CDRX Events Info") == 0) return 27;
    if (strcmp(msgtype, "NR5G MAC UCI Information") == 0) return 28;
    if (strcmp(msgtype, "NR5G MAC Flow Control") == 0) return 29;
    if (strcmp(msgtype, "NR5G MAC CSF Report") == 0) return 30;
    if (strcmp(msgtype, "NR5G ML1 Searcher Measurement Database Update Ext") == 0) return 31;
    if (strcmp(msgtype, "NR5G RRC OTA Packet") == 0) return 32;
    if (strcmp(msgtype, "NR5G MAC RACH Attempt") == 0) return 33;
    if (strcmp(msgtype, "NR5G MAC UCI Payload Information") == 0) return 34;
    if (strcmp(msgtype, "NR5G ML1 Searcher Conn Eval") == 0) return 35;
    if (strcmp(msgtype, "NR5G RLC UL Status PDU") == 0) return 36;
    if (strcmp(msgtype, "NR5G ML1 Antenna Switch Diversity") == 0) return 37;
    if (strcmp(msgtype, "NR5G LL1 FW Serving FTL") == 0) return 38;
    if (strcmp(msgtype, "NR5G ML1 Search HO Acq Confirm") == 0) return 39;
    if (strcmp(msgtype, "NR5G L2 UL Data PDU") == 0) return 40;
    if (strcmp(msgtype, "NR5G LL1 FW RX Control AGC") == 0) return 41;
    if (strcmp(msgtype, "NR5G MAC UL Physical Channel Schedule Report") == 0) return 42;
    if (strcmp(msgtype, "NR5G NAS SM5G") == 0) return 99; // Placeholder for NAS msg
    if (strcmp(msgtype, "NR5G NAS MM5G") == 0) return 100; // Placeholder for NAS msg
    if (strcmp(msgtype, "LTE RRC OTA Packet") == 0) return 101; // Placeholder for NAS msg
    if (strcmp(msgtype, "LTE ML1 DCI Information Report") == 0) return 102;
    if (strcmp(msgtype, "LTE MAC UL Transport Block") == 0) return 103;
    if (strcmp(msgtype, "LTE RLC DL AM Control PDU") == 0) return 104;
    if (strcmp(msgtype, "LTE PDCP DL Data PDU") == 0) return 105;
    if (strcmp(msgtype, "LTE PDCP UL Delay Statistics") == 0) return 106;
    if (strcmp(msgtype, "LTE RRC Supported CA Combos") == 0) return 107;
    if (strcmp(msgtype, "LTE LL1 Serving Cell Measurement Results") == 0) return 108;
    if (strcmp(msgtype, "LTE LL1 PCFICH Decoding Results") == 0) return 109;
    if (strcmp(msgtype, "LTE LL1 RACH TX Report") == 0) return 110;
    if (strcmp(msgtype, "LTE ML1 Random Access Request MSG1 Report") == 0) return 111;
    if (strcmp(msgtype, "LTE ML1 Random Access Response MSG2 Report") == 0) return 112;
    if (strcmp(msgtype, "LTE UE Identification Message MSG3 Report") == 0) return 113;
    if (strcmp(msgtype, "LTE Contention Resolution Message MSG4 Report") == 0) return 114;
    if (strcmp(msgtype, "LTE ML1 GM TX Report") == 0) return 115;
    if (strcmp(msgtype, "LTE ML1 PDSCH Stat Indication") == 0) return 116;
    if (strcmp(msgtype, "LTE ML1 S Criteria Check Procedure") == 0) return 117;
    if (strcmp(msgtype, "LTE ML1 Idle Measurement Request") == 0) return 118;
    if (strcmp(msgtype, "LTE ML1 Serving Cell Measurements And Evaluation") == 0) return 119;
    if (strcmp(msgtype, "LTE ML1 Intra Frequency Cell Reselection Payload") == 0) return 120;
    if (strcmp(msgtype, "LTE ML1 CA Metrics Log Packet") == 0) return 121;
    if (strcmp(msgtype, "LTE ML1 AdvRx IC Cell List") == 0) return 122;
    if (strcmp(msgtype, "LTE ML1 Cell Measurement Results") == 0) return 123;
    if (strcmp(msgtype, "LTE ML1 Serving Cell Information") == 0) return 124;
    if (strcmp(msgtype, "LTE ML1 Common DC Offset") == 0) return 125;
    if (strcmp(msgtype, "LTE LL1 PUSCH Tx Report") == 0) return 126;
    if (strcmp(msgtype, "NR5G ML1 AFC Services") == 0) return 127;
    if (strcmp(msgtype, "LTE MAC DL Transport Block") == 0) return 128;
    if (strcmp(msgtype, "LTE RLC DL AM All PDU") == 0) return 129;
    if (strcmp(msgtype, "LTE RLC UL AM All PDU") == 0) return 130;
    if (strcmp(msgtype, "LTE RRC Serving Cell Info") == 0) return 131;
    if (strcmp(msgtype, "LTE LL1 PDCCH Decoding Results") == 0) return 132;
    if (strcmp(msgtype, "LTE LL1 PUCCH CSF Log") == 0) return 133;
    if (strcmp(msgtype, "LTE LL1 PUSCH CSF") == 0) return 134;
    if (strcmp(msgtype, "LTE ML1 Serving Cell Meas Response") == 0) return 135;
    if (strcmp(msgtype, "LTE ML1 Connected Mode Neighbor Meas Req/Resp") == 0) return 136;
    if (strcmp(msgtype, "LTE MAC RACH Trigger") == 0) return 137;
    if (strcmp(msgtype, "LTE MAC RACH Attempt") == 0) return 138;
    if (strcmp(msgtype, "LTE MAC UL Tx Statistics") == 0) return 139;
    if (strcmp(msgtype, "LTE RLC DL Config Log packet") == 0) return 140;
    if (strcmp(msgtype, "LTE RLC DL Statistics") == 0) return 141;
    if (strcmp(msgtype, "LTE RLC UL Config Log packet") == 0) return 142;
    if (strcmp(msgtype, "LTE RLC UL Statistics") == 0) return 143;
    if (strcmp(msgtype, "LTE PDCP DL Statistics") == 0) return 144;
    if (strcmp(msgtype, "LTE PDCP UL Data PDU") == 0) return 145;
    if (strcmp(msgtype, "LTE PDCP UL Ctrl PDU") == 0) return 146;
    if (strcmp(msgtype, "LTE PDCP UL Statistics") == 0) return 147;
    if (strcmp(msgtype, "LTE PDCP UL SRB Integrity Data PDU") == 0) return 148;
    if (strcmp(msgtype, "LTE LL1 PDSCH Demapper Configuration") == 0) return 149;
    if (strcmp(msgtype, "LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results") == 0) return 150;
    if (strcmp(msgtype, "LTE ML1 PUSCH Power Control") == 0) return 151;
    if (strcmp(msgtype, "LTE Grant Manager Dedicated Configuration") == 0) return 152;
    if (strcmp(msgtype, "LTE Grant Manager Common Configuration") == 0) return 153;
    if (strcmp(msgtype, "LTE Downlink Common Configuration") == 0) return 154;
    if (strcmp(msgtype, "LTE Uplink Dedicated Configuration") == 0) return 155;
    if (strcmp(msgtype, "LTE ML1 Coex State Info") == 0) return 156;
    if (strcmp(msgtype, "LTE ML1 Inter Frequency Log") == 0) return 157;
    if (strcmp(msgtype, "LTE ML1 Idle Neighbor Cell Measurement Req/Resp") == 0) return 158;
    if (strcmp(msgtype, "LTE ML1 Idle IRAT Measurement Request") == 0) return 159;
    if (strcmp(msgtype, "LTE NAS EMM State") == 0) return 160;
    if (strcmp(msgtype, "LTE PDCP DL SRB Integrity Data PDU") == 0) return 161;
    if (strcmp(msgtype, "LTE PDCP UL Config") == 0) return 162;
    if (strcmp(msgtype, "LTE PDCP UL Cipher Data PDU") == 0) return 163;
    if (strcmp(msgtype, "LTE RRC MIB Message Log Packet") == 0) return 164;
    if (strcmp(msgtype, "LTE NAS ESM Plain OTA Incoming Message") == 0) return 165;
    if (strcmp(msgtype, "LTE NAS ESM Plain OTA Outgoing Message") == 0) return 166;
    if (strcmp(msgtype, "LTE NAS ESM Bearer Context Info") == 0) return 167;
    if (strcmp(msgtype, "LTE NAS EMM Plain OTA Incoming Message") == 0) return 168;
    if (strcmp(msgtype, "LTE NAS EMM Plain OTA Outgoing Message") == 0) return 169;
    if (strcmp(msgtype, "LTE RLC UL AM Control PDU") == 0) return 170;
    if (strcmp(msgtype, "LTE NAS ESM Security Protected Outgoing Msg") == 0) return 171;
    if (strcmp(msgtype, "LTE NAS ESM Bearer Context State") == 0) return 172;
    if (strcmp(msgtype, "LTE NAS EMM Security Protected Incoming Msg") == 0) return 173;
    if (strcmp(msgtype, "LTE NAS EMM Security Protected Outgoing Msg") == 0) return 174;
    if (strcmp(msgtype, "LTE ML1 SRS Power Control Report") == 0) return 175;
    if (strcmp(msgtype, "LTE ML1 GSM Measurements") == 0) return 176;
    if (strcmp(msgtype, "LTE ML1 TDD Configuration") == 0) return 177;
    if (strcmp(msgtype, "LTE ML1 IRAT NR Meas Results") == 0) return 178;
    if (strcmp(msgtype, "LTE MAC Configuration") == 0) return 179;
    if (strcmp(msgtype, "LTE MAC UL Buffer Status Internal") == 0) return 180;
    if (strcmp(msgtype, "LTE PDCP DL Config") == 0) return 181;
    if (strcmp(msgtype, "LTE PDCP DL Ctrl PDU") == 0) return 182;
    if (strcmp(msgtype, "LTE PDCP DL Cipher Data PDU") == 0) return 183;
    if (strcmp(msgtype, "LTE PHY Serving Cell COM Loop") == 0) return 184;
    if (strcmp(msgtype, "LTE PHY PDSCH Decoding Result") == 0) return 185;
    if (strcmp(msgtype, "LTE PHY PUCCH Tx Report") == 0) return 186;
    if (strcmp(msgtype, "LTE PDCCH PHICH Indication Report") == 0) return 187;
    if (strcmp(msgtype, "LTE PUCCH Power Control") == 0) return 188;
    if (strcmp(msgtype, "LTE PHY CDMA MEAS") == 0) return 189;
    if (strcmp(msgtype, "LTE PHY IRAT MDB") == 0) return 190;
    if (strcmp(msgtype, "LTE PHY RLM Report") == 0) return 191;
    if (strcmp(msgtype, "LTE PHY System Scan Results") == 0) return 192;
    if (strcmp(msgtype, "LTE PHY CDRX Events Info") == 0) return 193;
    if (strcmp(msgtype, "LTE PHY BPLMN Cell Request") == 0) return 194;
    if (strcmp(msgtype, "LTE PHY BPLMN Cell Confirm") == 0) return 195;
    if (strcmp(msgtype, "LTE NB1 Random Access Request Report") == 0) return 196;
    if (strcmp(msgtype, "LTE NB1 Random Access Response Report") == 0) return 197;
    if (strcmp(msgtype, "LTE NB1 UE Identification Message Report") == 0) return 198;
    if (strcmp(msgtype, "LTE NB1 Contention Resolution Message Report") == 0) return 199;
    if (strcmp(msgtype, "LTE NB1 ML1 GM DCI Info") == 0) return 200;
    if (strcmp(msgtype, "LTE NB1 ML1 GM TX Report") == 0) return 201;
    if (strcmp(msgtype, "LTE NB1 ML1 GM PDSCH STAT Ind") == 0) return 202;
    if (strcmp(msgtype, "LTE NB1 ML1 CDRX Events Info") == 0) return 203;
    if (strcmp(msgtype, "LTE NB1 ML1 Sum Sys Info") == 0) return 204;
    if (strcmp(msgtype, "LTE NB1 ML1 Cell Resel") == 0) return 205;
    if (strcmp(msgtype, "LTE NB1 ML1 Serv Cell Meas Response") == 0) return 206;
    if (strcmp(msgtype, "LTE NB1 NBR Cell Meas") == 0) return 207;
    if (strcmp(msgtype, "LTE NB1 ML1 Search PBCH Decode") == 0) return 208;
    if (strcmp(msgtype, "LTE NB1 ML1 DLM Decode Page") == 0) return 209;
    else
    {
        return -1; // unknown msg name
    }
}




char* generate_cfg(const char* msgtype_list[], int logcode_num)
{
    int equip_id = -1;
    int highest = 0;

    for(int i = 0; i < logcode_num; i++)
    {
        int cur_index = map_msgtype_index(msgtype_list[i]);
        int cur_logcode = map_index_logcode(cur_index);

        printf("Current log index: %d, logcode: 0x%04X\n", cur_index, cur_logcode);
        
        if (cur_logcode == -1) 
        {
            printf("Error: Invalid log index %d\n", msgtype_list[i]);
            return NULL;
        }
        int e = get_equip_id(cur_logcode);
        if (equip_id == -1) 
        {
            equip_id = e;
            highest = (highest > get_item_id(cur_logcode)) ? highest : get_item_id(cur_logcode);
        } 
        else if (equip_id == e) 
        {
            highest = (highest > get_item_id(cur_logcode)) ? highest : get_item_id(cur_logcode);
        } 
        else 
        {
            equip_id = -1;
            break;
        }
    }
    switch (equip_id) 
    {
        case 0x00000001:    // CDMA, _1xEV, ......
            highest = 0x00000FD3;
            break;
        case 0x00000004:    // WCDMA, ......
            highest = 0x00000920;
            break;
        case 0x00000007:    // UMTS, ......
            highest = 0x00000B56;
            break;
        case 0x0000000b:    // LTE, 5G ......
            highest = 0x00000FFF;
            break;
        default:
            break;
    }
    int mask_len = (highest / 8) + 1;
    int buf_size = sizeof(char) * 4 + sizeof(int) * 3 + mask_len;
    
    char* buf = (char*)malloc(buf_size);

    buf[0] = 115; // 0x73
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    *((int *)(buf + 4)) = 3;
    *((int *)(buf + 8)) = equip_id;
    *((int *)(buf + 12)) = highest + 1;
    char* mask = buf + 16;
    memset(mask, 0, mask_len);
    
    for (int i = 0; i < logcode_num; i++) 
    {
        int cur_index = map_msgtype_index(msgtype_list[i]);
        int cur_logcode = map_index_logcode(cur_index);

        int id = cur_logcode & 0x0FFF;
        mask[id / 8] |= 1 << (id % 8);
    }
    return buf;

    // cfg_file.close();
}



void decode_header(const char *output_frame, int start_index, uint64_t *msg_header)
{
    //msg_len
    int log_msg_len_start_index = start_index;
    uint16_t msglen_1 = (uint16_t)(output_frame[log_msg_len_start_index] & 0xFF);
    uint16_t msglen_2 = (uint16_t)(output_frame[log_msg_len_start_index+1] & 0xFF);
    uint16_t msg_len = (msglen_2<<8)+msglen_1;

    // logcode
    int logcode_start_index = start_index+2;
    uint16_t logcode_1stByte = (uint16_t)(output_frame[logcode_start_index] & 0xFF);
    uint16_t logcode_2ndByte = (uint16_t)(output_frame[logcode_start_index+1] & 0xFF);
    int logcode = (logcode_2ndByte<<8)+logcode_1stByte;
    // logcode_index
    int logcode_index = map_logcode_index(logcode);
    

    //timestamp
    int timestamp_start_index = start_index+4;
    uint64_t t_1 = (uint64_t)(output_frame[timestamp_start_index] & 0xFF);
    uint64_t t_2 = (uint64_t)(output_frame[timestamp_start_index+1] & 0xFF);
    uint64_t t_3 = (uint64_t)(output_frame[timestamp_start_index+2] & 0xFF);
    uint64_t t_4 = (uint64_t)(output_frame[timestamp_start_index+3] & 0xFF);
    uint64_t t_5 = (uint64_t)(output_frame[timestamp_start_index+4] & 0xFF);
    uint64_t t_6 = (uint64_t)(output_frame[timestamp_start_index+5] & 0xFF);
    uint64_t t_7 = (uint64_t)(output_frame[timestamp_start_index+6] & 0xFF);
    uint64_t t_8 = (uint64_t)(output_frame[timestamp_start_index+7] & 0xFF);

    uint64_t timestamp = ((t_8<<56)|(t_7<<48)|(t_6<<40)|(t_5<<32)|(t_4<<24)|(t_3<<16)|(t_2<<8)|t_1);

    // This version may not be true
    int version_start_index = start_index+12;
    int version = ((output_frame[version_start_index+3] & 0xFF)<<24) | ((output_frame[version_start_index+2] & 0xFF)<<16) | ((output_frame[version_start_index+1] & 0xFF)<<8) | ((output_frame[version_start_index] & 0xFF));

    msg_header[0]=msg_len;
    msg_header[1]=logcode_index;
    msg_header[2]=timestamp;
    msg_header[3]=version;
}      




/* LTE decoders are written for one version each (the 1-byte version at the start of the payload) and several of them
 * fail on data of another version.  Only versions listed here are passed to them; other versions are reported and
 * skipped.  Returns 1 if logcode is not an LTE code handled here or the version is supported. */
static int lte_version_supported(int logcode, int version_4B)
{
    int v = version_4B & 0xFF;
    switch (logcode)
    {
    case 0xB083: return v == 48;
    case 0xB0A1: return v == 53 || v == 55;
    case 0xB0B6: return v == 56;
    case 0xB0CD: return v == 41;
    case 0xB116: return v == 21 || v == 22;  /* v22: same 48-byte layout as v21 */
    case 0xB12A: return v == 161;
    case 0xB144: return v == 161;
    case 0xB167: return v == 40;
    case 0xB168: return v == 24;
    case 0xB169: return v == 40;
    case 0xB16A: return v == 1;
    case 0xB16C: return v == 48 || v == 49 || v == 50;
    case 0xB064: return v == 1;
    case 0xB16D: return v == 49 || v == 51;
    case 0xB173: return v == 48 || v == 50;
    case 0xB17A: return v == 1;
    case 0xB17D: return v == 1;
    case 0xB17F: return v == 5;
    case 0xB181: return v == 1;
    case 0xB184: return v == 50;
    case 0xB18F: return v == 54 || v == 57;
    case 0xB196: return v == 41 || v == 42;
    case 0xB197: return v == 2;
    case 0xB1B2: return v == 49 || v == 50;
    case 0xB139: return v == 161 || v == 162;
    case 0xB063: return v == 49 || v == 50;
    case 0xB082: return v == 48;
    case 0xB092: return v == 1 || v == 56 || v == 57;
    case 0xB0C2: return v == 3;
    case 0xB130: return v == 163;
    case 0xB14D: return v == 162 || v == 163 || v == 164;
    case 0xB14E: return v == 163 || v == 164;
    case 0xB193: return v == 1;
    case 0xB195: return v == 1;
    case 0xB061: return v == 1;
    case 0xB062: return v == 1;
    case 0xB067: return v == 1;
    case 0xB081: return v == 49 || v == 50 || v == 52;
    case 0xB087: return v == 49 || v == 50;
    case 0xB091: return v == 1 || v == 59;
    case 0xB097: return v == 1 || v == 56 || v == 57;
    case 0xB0A4: return v == 51 || v == 52;
    case 0xB0B1: return v == 59 || v == 60;
    case 0xB0B2: return v == 56;
    case 0xB0B4: return v == 1 || v == 59;
    case 0xB0B5: return v == 1 || v == 56;
    case 0xB126: return v == 144 || v == 163;
    case 0xB179: return v == 4 || v == 56;
    case 0xB16E: return v == 48 || v == 51;
    case 0xB165: return v == 5;
    case 0xB164: return v == 40;
    case 0xB160: return v == 2;
    case 0xB163: return v == 3;
    case 0xB1B9: return v == 2;
    case 0xB19E: return v == 2;
    case 0xB192: return v == 1;
    case 0xB187: return v == 1;
    case 0xB0EE: return v == 2;
    case 0xB0A5: return v == 1;
    case 0xB0B0: return v == 1;
    case 0xB0B3: return v == 1;
    case 0xB0C1: return v == 2;
    case 0xB0E2: return v == 1;
    case 0xB0E3: return v == 1;
    case 0xB0E5: return v == 1;
    case 0xB0EC: return v == 1;
    case 0xB0ED: return v == 1;
    case 0xB093: return v == 56;
    case 0xB0E1: return v == 1;
    case 0xB0E4: return v == 1;
    case 0xB0EA: return v == 1;
    case 0xB0EB: return v == 1;
    case 0xB171: return v == 24;
    case 0xB19D: return v == 1;
    case 0xB1B0: return v == 1;
    case 0xB1F5: return v == 1;
    case 0xB060: return v == 1;
    case 0xB066: return v == 1 || v == 48;
    case 0xB0A0: return v == 1;
    case 0xB0A2: return v == 1;
    case 0xB0A3: return v == 1;
    case 0xB121: return v == 22 || v == 41;
    case 0xB132: return v == 24 || v == 27 || v == 44 || v == 105 || v == 106 || v == 124 || v == 125 || v == 126 || v == 143 || v == 168;
    case 0xB13C: return v == 21 || v == 22 || v == 43 || v == 101 || v == 121 || v == 142 || v == 162;
    case 0xB16B: return v == 5 || v == 25 || v == 33 || v == 34 || v == 42 || v == 49;
    case 0xB16F: return v == 4 || v == 24 || v == 49;
    case 0xB185: return v == 1;
    case 0xB188: return v == 1;
    case 0xB18A: return v == 1;
    case 0xB18E: return v == 2 || v == 32 || v == 41;
    case 0xB198: return v == 1 || v == 2;
    case 0xB1A1: return v == 4;
    case 0xB1A2: return v == 4;
    case 0xB244: return v == 3;
    case 0xB245: return v == 2;
    case 0xB246: return v == 2;
    case 0xB24B: return v == 1;
    case 0xB24C: return v == 4;
    case 0xB250: return v == 1;
    default: return 1;
    }
}

/* The same for the NR messages, which carry a 4-byte version.  0xB821 is not listed because its decoder is chosen by the
 * RRC release in the packet, and 0xB800 / 0xB80A because their decoders check the version themselves. */
static int nr_version_supported(int logcode, int version_4B)
{
    int v = version_4B;
    switch (logcode)
    {
    case 0xB801: return v == 1;
    case 0xB80C: return v == 1;
    case 0xB814: return v == 1;
    case 0xB815: return v == 1;
    case 0xB822: return v == 1 || v == 3 || v == 131072;
    case 0xB823: return v == 4 || v == 196608;
    case 0xB825: return v == 8 || v == 131072 || v == 196611;
    case 0xB826: return v == 7;
    case 0xB840: return v == 6 || v == 131073 || v == 196608;
    case 0xB842: return v == 5 || v == 6;
    case 0xB84B: return v == 5 || v == 131073 || v == 196609;
    case 0xB84D: return v == 4 || v == 196608;
    case 0xB84E: return v == 1;
    case 0xB857: return v == 6;
    case 0xB860: return v == 9 || v == 131074 || v == 196611;
    case 0xB861: return v == 196609;
    case 0xB868: return v == 4 || v == 131072 || v == 196609;
    case 0xB869: return v == 196609;
    case 0xB870: return v == 196611;
    case 0xB871: return v == 5 || v == 131073 || v == 196612;
    case 0xB872: return (v >= 0 && v <= 4) || v == 131073 || v == 196616;
    case 0xB873: return v == 196611;
    case 0xB881: return v == 131073 || v == 131074 || v == 196609;
    case 0xB883: return v == 131083 || v == 131089 || v == 196623;
    case 0xB885: return v == 5 || v == 131077 || v == 131084 || v == 196617;
    case 0xB886: return v == 3 || v == 131075 || v == 131077 || v == 196610;
    case 0xB887: return v == 5 || v == 131077 || v == 196611;
    case 0xB888: return v == 131074 || v == 196608;
    case 0xB889: return v == 131073 || v == 196615;
    case 0xB88A: return v == 131079 || v == 131081 || v == 196616;
    case 0xB890: return v == 131073 || v == 131074 || v == 196613;
    case 0xB896: return v == 131072 || v == 196608;
    case 0xB89B: return v == 2 || v == 131074 || v == 196608;
    case 0xB89C: return v == 131073 || v == 196608;
    case 0xB8A7: return v == 131073 || v == 131075 || v == 196613;
    case 0xB8C9: return v == 131072;
    case 0xB8DD: return v == 7 || v == 131080;
    case 0xB96F: return v == 131073 || v == 131075;
    case 0xB97F: return v == 131073 || v == 131079 || v == 131080 || v == 131081;
    case 0xB98F: return v == 131074;
    case 0xB992: return v == 131074;
    case 0xB9BF: return v == 131079;
    default: return 1;
    }
}

static int decode_packet(uint8_t *hex_data, size_t file_size, int msg_index, int *index_in, uint64_t time_in_us_total, int crc_check, int check_format, int pkt_type, int msg_len, int version_4B)
{
    uint8_t *output = NULL;
    int index = *index_in;
    int logcode = map_index_logcode(msg_index);

    /* New message versions (new_version_decoders, NVD_*): only these exact (log code, version) pairs are
       intercepted here; every other version continues to the existing decoders below unchanged. */
    if (!lte_version_supported(logcode, version_4B))
    {
        printf("Unsupported version %d for logcode 0x%04X, not decoded\n", version_4B & 0xFF, logcode);
        return 0;
    }
    if (!nr_version_supported(logcode, version_4B))
    {
        printf("Unsupported version %d for logcode 0x%04X, not decoded\n", version_4B, logcode);
        return 0;
    }
    {
        int nvd_rc = nvd_glue_decode(logcode, version_4B, hex_data, file_size, &index);
        if (nvd_rc != 0)
        {
            *index_in = index;
            return nvd_rc;
        }
    }

    switch (logcode)
    {
    case 0xB083:
    {
        // printf("in B083 branch\n");
        decode_B083(hex_data, file_size, &index);
        *index_in = index;
        return 83;
    }
    case 0xB0A1:
    {
        if ((version_4B & 0xFF) == 55)   /* LTE log packets carry a 1-byte version */
        {
            decode_B0A1_v55(hex_data, file_size, &index);
        }
        else
        {
            decode_B0A1(hex_data, file_size, &index);
        }
        *index_in = index;
        return 161;
    }
    case 0xB0B6:
    {
        decode_B0B6(hex_data, file_size, &index);
        *index_in = index;
        return 182;
    }
    case 0xB0CD:
    {
        decode_B0CD(hex_data, file_size, &index);
        *index_in = index;
        return 205;
    }
    case 0xB116:
    {
        decode_B116(hex_data, file_size, &index);
        *index_in = index;
        return 278;
    }
    case 0xB12A:
    {
        decode_B12A(hex_data, file_size, &index);
        *index_in = index;
        return 298;
    }
    case 0xB144:
    {
        decode_B144(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB167:
    {
        decode_B167(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB168:
    {
        decode_B168(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB169:
    {
        decode_B169(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB16A:
    {
        decode_B16A(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB16C:
    {
        if ((version_4B & 0xFF) == 48)   /* LTE log packets carry a 1-byte version */
        {
            decode_B16C_v48(hex_data, file_size, &index, time_in_us_total, logcode);
        }
        else if ((version_4B & 0xFF) == 50)
        {
            /* v50: DL grant layout changed; pass the end of this packet (msg_len includes the 12-byte log header) */
            decode_B16C_v50(hex_data, (size_t)(index + msg_len - 12), &index);
        }
        else
        {
            decode_B16C(hex_data, file_size, &index);
        }
        *index_in = index;
        return 1;
    }
    case 0xB064:
    {
        /* bounded by the end of this packet (msg_len includes the 12-byte log header) */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_B064(hex_data, pkt_end, &index, time_in_us_total, logcode);
        *index_in = index;
        return 100;
    }
    case 0xB16D:
    {
        if ((version_4B & 0xFF) == 51)   /* LTE log packets carry a 1-byte version */
        {
            decode_B16D_v51(hex_data, file_size, &index);
        }
        else
        {
            decode_B16D(hex_data, file_size, &index);
        }
        *index_in = index;
        return 324;
    }
    case 0xB173:
    {
        if ((version_4B & 0xFF) == 50)   /* LTE log packets carry a 1-byte version */
        {
            decode_B173_v50(hex_data, file_size, &index, time_in_us_total, logcode);
        }
        else
        {
            decode_B173(hex_data, file_size, &index, time_in_us_total, logcode);
        }
        *index_in = index;
        return 173;
    }
    case 0xB17A:
    {
        decode_B17A(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB17D:
    {
        decode_B17D(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB17F:
    {
        decode_B17F(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB181:
    {
        decode_B181(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB184:
    {
        decode_B184(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB18F:
    {
        if ((version_4B & 0xFF) == 57)   /* LTE log packets carry a 1-byte version */
        {
            decode_B18F_v57(hex_data, file_size, &index);
        }
        else
        {
            decode_B18F(hex_data, file_size, &index);
        }
        *index_in = index;
        return 324;
    }
    case 0xB196:
    {
        if ((version_4B & 0xFF) == 42)   /* LTE log packets carry a 1-byte version */
        {
            decode_B196_v42(hex_data, file_size, &index);
        }
        else
        {
            decode_B196(hex_data, file_size, &index);
        }
        *index_in = index;
        return 324;
    }
    case 0xB197:
    {
        decode_B197(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB1B2:
    {
        if ((version_4B & 0xFF) == 50)   /* LTE log packets carry a 1-byte version */
        {
            decode_B1B2_v50(hex_data, file_size, &index);
        }
        else
        {
            decode_B1B2(hex_data, file_size, &index);
        }
        *index_in = index;
        return 324;
    }
    case 0xB0C0:
    {
        printf("in B0C0 branch\n");
        decode_LTE_RRC_OTA_Packet_v16_1_0(hex_data, file_size, &index);
        *index_in = index;
        return 325;
    }
    case 0xB801:
    {
        decode_NR5G_NAS_SM5G_Plain_OTA_Outgoing_Msg_v1(hex_data, file_size, &index);
        *index_in = index;
        return 801;
    }
    case 0xB80C:
    {
        decode_NR5G_NAS_MM5G_State_v1(hex_data, file_size, &index);
        *index_in = index;
        return 324;
    }
    case 0xB814:
    {
        decode_NR5G_NAS_Plain_Message_Container_v1(hex_data, file_size, &index, msg_len);
        *index_in = index;
        return 814;
    }
    case 0xB815:
    {
        decode_NR5G_NAS_MM5G_NSSAI_Info_v1(hex_data, file_size, &index);
        *index_in = index;
        return 815;
    }
    case 0xB822:
    {
        decode_NR5G_RRC_MIB_Info_v1(hex_data, file_size, &index);
        *index_in = index;
        return 822;
    }
    case 0xB823:
    {
        decode_NR5G_RRC_Serving_Cell_Info_v4(hex_data, file_size, &index);
        *index_in = index;
        return 823;
    }
    case 0xB825:
    {
        decode_NR5G_RRC_Configuration_Info_v8(hex_data, file_size, &index);
        *index_in = index;
        return 825;
    }
    case 0xB826:
    {
        decode_NR5G_RRC_Supported_CA_Combos_v7(hex_data, file_size, &index);
        *index_in = index;
        return 826;
    }
    case 0xB840:
    {
        decode_NR5G_PDCP_DL_Data_Pdu_v6(hex_data, file_size, &index);
        *index_in = index;
        return 840;
    }
    case 0xB842:
    {
        decode_NR5G_PDCP_DL_Rbs_Stats_v5(hex_data, file_size, &index);
        *index_in = index;
        return 842;
    }
    case 0xB84B:
    {
        decode_NR5G_L2_DL_Config_v5(hex_data, file_size, &index);
        *index_in = index;
        return 2123;
    }
    case 0xB84D:
    {
        decode_NR5G_RLC_DL_Stats_v196608(hex_data, file_size, &index);
        *index_in = index;
        return 2125;
    }
    case 0xB84E:
    {
        decode_NR5G_RLC_DL_Status_PDU_v1(hex_data, file_size, &index);
        *index_in = index;
        return 2126;
    }
    case 0xB857:
    {
        decode_NR5G_L2_DL_DATA_PDU_v6(hex_data, file_size, &index);
        *index_in = index;
        return 2135;
    }
    case 0xB860:
    {
        decode_NR5G_PDCP_UL_Stats_v9(hex_data, file_size, &index);
        *index_in = index;
        return 2144;
    }
    case 0xB861:
    {
        decode_NR5G_PDCP_UL_Control_Pdu_v196609(hex_data, file_size, &index);
        *index_in = index;
        return 2161;
    }
    case 0xB868:
    {
        decode_NR5G_RLC_UL_Stats_v4(hex_data, file_size, &index);
        *index_in = index;
        return 2168;
    }
    case 0xB871:
    {
        decode_NR5G_L2_UL_Config_v5(hex_data, file_size, &index);
        *index_in = index;
        return 2171;
    }
    case 0xB139:
    {
        /* LTE LL1 PUSCH Tx Report: LTE packets carry a 1-byte version (version_4B & 0xFF) */
        if ((version_4B & 0xFF) == 161)
        {
            decode_NVD_B139_v161(hex_data, file_size, &index);
        }
        else if ((version_4B & 0xFF) == 162)
        {
            decode_NVD_B139_v162(hex_data, (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size, &index);
        }
        *index_in = index;
        return 139;
    }
    case 0xB063:
    {
        /* LTE MAC DL Transport Block: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 49)
        {
            decode_NVD_B063_v49(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 50)
        {
            decode_NVD_B063_v50(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 63;
    }
    case 0xB082:
    {
        /* LTE RLC DL AM All PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 48)
        {
            decode_NVD_B082_v48(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 82;
    }
    case 0xB092:
    {
        /* LTE RLC UL AM All PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B092_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B092_v56(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 57)
        {
            decode_NVD_B092_v57(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 92;
    }
    case 0xB0C2:
    {
        /* LTE RRC Serving Cell Info: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 3)
        {
            decode_NVD_B0C2_v3(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 194;
    }
    case 0xB130:
    {
        /* LTE LL1 PDCCH Decoding Results: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 163)
        {
            decode_NVD_B130_v163(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 130;
    }
    case 0xB14D:
    {
        /* LTE LL1 PUCCH CSF Log: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 162)
        {
            decode_NVD_B14D_v162(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 163)
        {
            decode_NVD_B14D_v163(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 164)
        {
            decode_NVD_B14D_v164(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 145;
    }
    case 0xB14E:
    {
        /* LTE LL1 PUSCH CSF: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 163)
        {
            decode_NVD_B14E_v163(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 164)
        {
            decode_NVD_B14E_v164(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 146;
    }
    case 0xB193:
    {
        /* LTE ML1 Serving Cell Meas Response: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B193_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 193;
    }
    case 0xB195:
    {
        /* LTE ML1 Connected Mode Neighbor Meas Req/Resp: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B195_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 195;
    }
    case 0xB061:
    {
        /* LTE MAC RACH Trigger: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B061_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 61;
    }
    case 0xB062:
    {
        /* LTE MAC RACH Attempt: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B062_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 62;
    }
    case 0xB067:
    {
        /* LTE MAC UL Tx Statistics: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B067_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 67;
    }
    case 0xB081:
    {
        /* LTE RLC DL Config Log packet: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 49)
        {
            decode_NVD_B081_v49(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 50)
        {
            decode_NVD_B081_v50(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 52)
        {
            decode_NVD_B081_v52(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 81;
    }
    case 0xB087:
    {
        /* LTE RLC DL Statistics: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 49)
        {
            decode_NVD_B087_v49(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 50)
        {
            decode_NVD_B087_v50(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 87;
    }
    case 0xB091:
    {
        /* LTE RLC UL Config Log packet: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B091_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 59)
        {
            decode_NVD_B091_v59(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 91;
    }
    case 0xB097:
    {
        /* LTE RLC UL Statistics: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B097_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B097_v56(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 57)
        {
            decode_NVD_B097_v57(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 97;
    }
    case 0xB0A4:
    {
        /* LTE PDCP DL Statistics: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 51)
        {
            decode_NVD_B0A4_v51(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 52)
        {
            decode_NVD_B0A4_v52(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 164;
    }
    case 0xB0B1:
    {
        /* LTE PDCP UL Data PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 59)
        {
            decode_NVD_B0B1_v59(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 60)
        {
            decode_NVD_B0B1_v60(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 177;
    }
    case 0xB0B2:
    {
        /* LTE PDCP UL Ctrl PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B0B2_v56(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 178;
    }
    case 0xB0B4:
    {
        /* LTE PDCP UL Statistics: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0B4_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 59)
        {
            decode_NVD_B0B4_v59(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 180;
    }
    case 0xB0B5:
    {
        /* LTE PDCP UL SRB Integrity Data PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0B5_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B0B5_v56(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 181;
    }
    case 0xB126:
    {
        /* LTE LL1 PDSCH Demapper Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 144)
        {
            decode_NVD_B126_v144(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 163)
        {
            decode_NVD_B126_v163(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 294;
    }
    case 0xB179:
    {
        /* LTE ML1 Connected Mode LTE Intra-Frequency Measurement Results: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 4)
        {
            decode_NVD_B179_v4(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B179_v56(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 377;
    }
    case 0xB16E:
    {
        /* LTE ML1 PUSCH Power Control: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 48)
        {
            decode_NVD_B16E_v48(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 51)
        {
            decode_NVD_B16E_v51(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 366;
    }
    case 0xB165:
    {
        /* LTE Grant Manager Dedicated Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 5)
        {
            decode_NVD_B165_v5(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 357;
    }
    case 0xB164:
    {
        /* LTE Grant Manager Common Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 40)
        {
            decode_NVD_B164_v40(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 356;
    }
    case 0xB160:
    {
        /* LTE Downlink Common Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B160_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 352;
    }
    case 0xB163:
    {
        /* LTE Uplink Dedicated Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 3)
        {
            decode_NVD_B163_v3(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 355;
    }
    case 0xB1B9:
    {
        /* LTE ML1 Coex State Info: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B1B9_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 441;
    }
    case 0xB19E:
    {
        /* LTE ML1 Inter Frequency Log: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B19E_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 414;
    }
    case 0xB192:
    {
        /* LTE ML1 Idle Neighbor Cell Measurement Req/Resp: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B192_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 402;
    }
    case 0xB187:
    {
        /* LTE ML1 Idle IRAT Measurement Request: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B187_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 391;
    }
    case 0xB0EE:
    {
        /* LTE NAS EMM State: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B0EE_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 238;
    }
    case 0xB0A5:
    {
        /* LTE PDCP DL SRB Integrity Data PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0A5_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 165;
    }
    case 0xB0B0:
    {
        /* LTE PDCP UL Config: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0B0_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 176;
    }
    case 0xB0B3:
    {
        /* LTE PDCP UL Cipher Data PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0B3_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 179;
    }
    case 0xB0C1:
    {
        /* LTE RRC MIB Message Log Packet: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B0C1_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 193;
    }
    case 0xB0E2:
    {
        /* LTE NAS ESM Plain OTA Incoming Message: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0E2_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 226;
    }
    case 0xB0E3:
    {
        /* LTE NAS ESM Plain OTA Outgoing Message: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0E3_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 227;
    }
    case 0xB0E5:
    {
        /* LTE NAS ESM Bearer Context Info: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0E5_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 229;
    }
    case 0xB0EC:
    {
        /* LTE NAS EMM Plain OTA Incoming Message: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0EC_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 236;
    }
    case 0xB0ED:
    {
        /* LTE NAS EMM Plain OTA Outgoing Message: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0ED_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 237;
    }
    case 0xB093:
    {
        /* LTE RLC UL AM Control PDU: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 56)
        {
            decode_NVD_B093_v56(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 147;
    }
    case 0xB0E1:
    {
        /* LTE NAS ESM Security Protected Outgoing Msg: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0E1_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 225;
    }
    case 0xB0E4:
    {
        /* LTE NAS ESM Bearer Context State: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0E4_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 228;
    }
    case 0xB0EA:
    {
        /* LTE NAS EMM Security Protected Incoming Msg: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0EA_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 234;
    }
    case 0xB0EB:
    {
        /* LTE NAS EMM Security Protected Outgoing Msg: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0EB_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 235;
    }
    case 0xB171:
    {
        /* LTE ML1 SRS Power Control Report: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 24)
        {
            decode_NVD_B171_v24(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 369;
    }
    case 0xB19D:
    {
        /* LTE ML1 GSM Measurements: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B19D_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 413;
    }
    case 0xB1B0:
    {
        /* LTE ML1 TDD Configuration: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B1B0_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 432;
    }
    case 0xB1F5:
    {
        /* LTE ML1 IRAT NR Meas Results: LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B1F5_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 501;
    }
    case 0xB060:
    {
        /* LTE MAC Configuration (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B060_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 96;
    }
    case 0xB066:
    {
        /* LTE MAC UL Buffer Status Internal (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B066_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 48)
        {
            decode_NVD_B066_v48(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 102;
    }
    case 0xB0A0:
    {
        /* LTE PDCP DL Config (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0A0_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 160;
    }
    case 0xB0A2:
    {
        /* LTE PDCP DL Ctrl PDU (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0A2_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 162;
    }
    case 0xB0A3:
    {
        /* LTE PDCP DL Cipher Data PDU (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B0A3_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 163;
    }
    case 0xB121:
    {
        /* LTE PHY Serving Cell COM Loop (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 22)
        {
            decode_NVD_B121_v22(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 41)
        {
            decode_NVD_B121_v41(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 289;
    }
    case 0xB132:
    {
        /* LTE PHY PDSCH Decoding Result (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 24)
        {
            decode_NVD_B132_v24(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 27)
        {
            decode_NVD_B132_v27(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 44)
        {
            decode_NVD_B132_v44(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 105)
        {
            decode_NVD_B132_v105(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 106)
        {
            decode_NVD_B132_v106(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 124)
        {
            decode_NVD_B132_v124(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 125)
        {
            decode_NVD_B132_v125(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 126)
        {
            decode_NVD_B132_v126(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 143)
        {
            decode_NVD_B132_v143(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 168)
        {
            decode_NVD_B132_v168(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 306;
    }
    case 0xB13C:
    {
        /* LTE PHY PUCCH Tx Report (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 21)
        {
            decode_NVD_B13C_v21(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 22)
        {
            decode_NVD_B13C_v22(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 43)
        {
            decode_NVD_B13C_v43(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 101)
        {
            decode_NVD_B13C_v101(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 121)
        {
            decode_NVD_B13C_v121(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 142)
        {
            decode_NVD_B13C_v142(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 162)
        {
            decode_NVD_B13C_v162(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 316;
    }
    case 0xB16B:
    {
        /* LTE PDCCH PHICH Indication Report (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 5)
        {
            decode_NVD_B16B_v5(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 25)
        {
            decode_NVD_B16B_v25(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 33)
        {
            decode_NVD_B16B_v33(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 34)
        {
            decode_NVD_B16B_v34(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 42)
        {
            decode_NVD_B16B_v42(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 49)
        {
            decode_NVD_B16B_v49(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 363;
    }
    case 0xB16F:
    {
        /* LTE PUCCH Power Control (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 4)
        {
            decode_NVD_B16F_v4(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 24)
        {
            decode_NVD_B16F_v24(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 49)
        {
            decode_NVD_B16F_v49(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 367;
    }
    case 0xB185:
    {
        /* LTE PHY CDMA MEAS (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B185_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 389;
    }
    case 0xB188:
    {
        /* LTE PHY IRAT MDB (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B188_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 392;
    }
    case 0xB18A:
    {
        /* LTE PHY RLM Report (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B18A_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 394;
    }
    case 0xB18E:
    {
        /* LTE PHY System Scan Results (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B18E_v2(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 32)
        {
            decode_NVD_B18E_v32(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 41)
        {
            decode_NVD_B18E_v41(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 398;
    }
    case 0xB198:
    {
        /* LTE PHY CDRX Events Info (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B198_v1(hex_data, pkt_end, &index);
        }
        else if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B198_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 408;
    }
    case 0xB1A1:
    {
        /* LTE PHY BPLMN Cell Request (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 4)
        {
            decode_NVD_B1A1_v4(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 417;
    }
    case 0xB1A2:
    {
        /* LTE PHY BPLMN Cell Confirm (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 4)
        {
            decode_NVD_B1A2_v4(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 418;
    }
    case 0xB240:
    {
        /* LTE NB1 Random Access Request Report: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B240_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 576;
    }
    case 0xB241:
    {
        /* LTE NB1 Random Access Response Report: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B241_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 577;
    }
    case 0xB242:
    {
        /* LTE NB1 UE Identification Message Report: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B242_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 578;
    }
    case 0xB243:
    {
        /* LTE NB1 Contention Resolution Message Report: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B243_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 579;
    }
    case 0xB244:
    {
        /* LTE NB1 ML1 GM DCI Info (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 3)
        {
            decode_NVD_B244_v3(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 580;
    }
    case 0xB245:
    {
        /* LTE NB1 ML1 GM TX Report (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B245_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 581;
    }
    case 0xB246:
    {
        /* LTE NB1 ML1 GM PDSCH STAT Ind (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 2)
        {
            decode_NVD_B246_v2(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 582;
    }
    case 0xB248:
    {
        /* LTE NB1 ML1 CDRX Events Info: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B248_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 584;
    }
    case 0xB24B:
    {
        /* LTE NB1 ML1 Sum Sys Info (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B24B_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 587;
    }
    case 0xB24C:
    {
        /* LTE NB1 ML1 Cell Resel (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 4)
        {
            decode_NVD_B24C_v4(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 588;
    }
    case 0xB24D:
    {
        /* LTE NB1 ML1 Serv Cell Meas Response: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B24D_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 589;
    }
    case 0xB24E:
    {
        /* LTE NB1 NBR Cell Meas: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B24E_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 590;
    }
    case 0xB250:
    {
        /* LTE NB1 ML1 Search PBCH Decode (ported from MobileInsight 6.0.0): LTE packets carry a 1-byte version (version_4B & 0xFF).
           The decoder is bounded by the end of this packet (msg_len includes the 12-byte log header). */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        if ((version_4B & 0xFF) == 1)
        {
            decode_NVD_B250_v1(hex_data, pkt_end, &index);
        }
        *index_in = index;
        return 592;
    }
    case 0xB251:
    {
        /* LTE NB1 ML1 DLM Decode Page: no reference decoder (MobileInsight 6.0.0 only registers the name). The version byte is decoded
           and the rest of the packet is printed as hex, for every version. Bounded by the end of this packet. */
        size_t pkt_end = (size_t)(index + msg_len - 12) < file_size ? (size_t)(index + msg_len - 12) : file_size;
        decode_NVD_B251_v0(hex_data, pkt_end, &index);
        *index_in = index;
        return 593;
    }
    case 0xB872:
    {
        if(version_4B <= 4)
        {
            decode_NR5G_L2_UL_TB_v4(hex_data, file_size, &index);
        }
        else if(version_4B == 131073)
        {
            decode_NR5G_L2_UL_TB_v131073(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_L2_UL_TB_v196616(hex_data, file_size, &index);
        }
        *index_in = index;
        return 2178;
    }
    case 0xB873:
    {
        decode_NR5G_L2_UL_BSR_v196611(hex_data, file_size, &index);
        *index_in = index;
        return 2179;
    }
    case 0xB881:
    {
        decode_NR5G_MAC_UL_TB_Stats_v196609(hex_data, file_size, &index);
        *index_in = index;
        return 2181;
    }
    case 0xB885:
    {
        if(version_4B == 131077 || version_4B == 5)   /* 131077 = 0x20005; comparing with 5 alone never matched */
        {
            decode_NR5G_MAC_DCI_Info_v131077(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_MAC_DCI_Info_v196617(hex_data, file_size, &index);
        }
        *index_in = index;
        return 2181;
    }
    case 0xB886:
    {
        decode_NR5G_MAC_DL_TB_Report_v3(hex_data, file_size, &index);
        *index_in = index;
        return 2182;
    }
    case 0xB887:
    {
        if(version_4B == 5)
        {
            decode_NR5G_MAC_PDSCH_Status_v5(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_MAC_PDSCH_Status_v196611(hex_data, file_size, &index);
        }
        
        *index_in = index;
        return 2183;
    }
    case 0xB888:
    {
        decode_NR5G_MAC_PDSCH_Stats_v196608(hex_data, file_size, &index);
        *index_in = index;
        return 2184;
    }
    case 0xB889:
    {
        decode_NR5G_MAC_RACH_Trigger_v196615(hex_data, file_size, &index);
        *index_in = index;
        return 2185;
    }
    case 0xB890:
    {
        decode_NR5G_MAC_CDRX_Events_Info_v131073(hex_data, file_size, &index);
        *index_in = index;
        return 2186;
    }
    case 0xB89B:
    {
        if(version_4B == 2)
        {
            decode_NR5G_MAC_UCI_Information_v2(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_MAC_UCI_Information_v196608(hex_data, file_size, &index);
        }
        *index_in = index;
        return 2187;
    }
    case 0xB89C:
    {
        decode_NR5G_MAC_Flow_Control_v131073(hex_data, file_size, &index);
        *index_in = index;
        return 2188;
    }
    case 0xB8A7:
    {
        if(version_4B == 131073)
        {
            decode_NR5G_MAC_CSF_Report_v131073(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_MAC_CSF_Report_v196613(hex_data, file_size, &index);
        }
        *index_in = index;
        return 2186;
    }
    case 0xB97F:
    {
        decode_NR5G_ML1_Searcher_Measurement_Database_Update_Ext_v131073(hex_data, file_size, &index);
        *index_in = index;
        return 999;
    }
    case 0xB821:
    {
        if(version_4B == 20)// we should use rrc_ver1 rrc_ver2 rrc_ver3 to distinguish the version
        {
            decode_NR5G_RRC_OTA_Packet_v1720(hex_data, file_size, &index);
        }
        else if(hex_data[index+4] == 15)
        {
            /* RRC release 15.x (e.g. packet versions 9 and 12): use the Rel-15.10 ASN.1 */
            decode_NR5G_RRC_OTA_Packet_V15_10_0(hex_data, file_size, &index);
        }
        else
        {
            decode_NR5G_RRC_OTA_Packet_v1660(hex_data, file_size, &index);
        }
        *index_in = index;
        return 2081;
    }
    case 0xB88A:
    {
        decode_NR5G_MAC_RACH_Attempt_v196616(hex_data, file_size, &index);
        *index_in = index;
        return 2186;
    }
    case 0xB896:
    {
        decode_NR5G_MAC_UCI_Payload_Information_v196608(hex_data, file_size, &index);
        *index_in = index;
        return 896;
    }
    case 0xB800:
    {
        // printf("in B800 branch\n");
        decode_NAS_800_v1(hex_data, file_size, &index, msg_len, time_in_us_total);
        *index_in = index;
        return 800;
    }
    case 0xB80A:
    {
        // printf("in B80A branch\n");
        decode_NAS_80A_v1(hex_data, file_size, &index, msg_len, time_in_us_total);
        *index_in = index;
        return 80;
    }
    case 0xB869:
    {
        decode_NR5G_RLC_UL_Status_PDU_v196609(hex_data, file_size, &index);
        *index_in = index;
        return 869;
    }
    case 0xB96F:
    {
        // printf("in B96F branch\n");
        decode_NR5G_ML1_Searcher_Conn_Eval_v131075(hex_data, file_size, &index);
        *index_in = index;
        return 969;
    }
    case 0xB98F:
    {
        decode_NR5G_ML1_Antenna_Switch_Diversity_v131074(hex_data, file_size, &index);
        *index_in = index;
        return 989;
    }
    case 0xB8DD:
    {
        // printf("in B8DD branch\n");
        decode_NR5G_LL1_FW_Serving_FTL_v7(hex_data, file_size, &index);
        *index_in = index;
        return 8;
    }
    case 0xB9BF:
    {
        // printf("in B9BF branch\n");
        decode_NR5G_ML1_Search_HO_Acq_Confirm_v131079(hex_data, file_size, &index);
        *index_in = index;
        return 999;
    }
    case 0xB870:
    {
        decode_NR5G_L2_UL_Data_PDU_v196611(hex_data, file_size, &index);
        *index_in = index;
        return 40;
    }
    case 0xB8C9:
    {
        decode_NR5G_LL1_FW_RX_Control_AGC_v131072(hex_data, file_size, &index);
        *index_in = index;
        return 41;
    }
    case 0xB883:
    {
        decode_NR5G_MAC_UL_Physical_Channel_Schedule_Report_v196623(hex_data, file_size, &index);
        *index_in = index;
        return 883;
    }
    default:
    {
        /* the log code is not in the message list; read it from the log header, which ends where the payload starts */
        if (index >= 12)
            printf("Unsupported logcode 0x%04X, not decoded\n", hex_data[index-10] | (hex_data[index-9] << 8));
        else
            printf("Unsupported logcode, not decoded\n");
        *index_in = index;
        // fclose(fp);
        return 999;
    }
    }

    return 0;
}

static __thread jmp_buf decode_fail_env;
static __thread int decode_fail_env_set = 0;

/* The decoders change the packet bytes in place and some of them look at a field before checking that it is inside the
 * packet, so they work on a copy of the packet that is followed by zeros. */
#define PACKET_MAX 65535
#define PACKET_PAD 65536
static __thread uint8_t *packet_copy = NULL;
static __thread int packet_copy_len = 0;

static uint8_t *copy_packet(const uint8_t *hex_data, int len)
{
    if (packet_copy == NULL)
    {
        packet_copy = calloc(1, PACKET_MAX + PACKET_PAD);
        if (packet_copy == NULL)
            return NULL;
    }
    memcpy(packet_copy, hex_data, len);
    if (packet_copy_len > len)
        memset(packet_copy + len, 0, packet_copy_len - len);
    packet_copy_len = len;
    return packet_copy;
}

void decode_fail(void)
{
    if (decode_fail_env_set)
        longjmp(decode_fail_env, 1);
    exit(65);
}

/* Decodes one packet.  A packet that cannot be decoded is reported with an "Unsupported ..." line and skipped; the
 * function always returns, so the caller can go on with the next packet. */
int S_D_V_decode(uint8_t *hex_data, size_t file_size, int msg_index, int *index_in, uint64_t time_in_us_total, int crc_check, int check_format, int pkt_type, int msg_len, int version_4B)
{
    int rc;
    int packet_end = msg_len > 12 ? *index_in + msg_len - 12 : 0;   /* msg_len includes the 12-byte log header */

    if (packet_end > 0 && packet_end <= PACKET_MAX)
    {
        uint8_t *copy = copy_packet(hex_data, packet_end);
        if (copy != NULL)
            hex_data = copy;
    }

    if (setjmp(decode_fail_env) != 0)
    {
        int logcode = map_index_logcode(msg_index);
        decode_fail_env_set = 0;
        set_packet_end(INT_MAX);
        /* LTE messages (0xB0xx - 0xB2xx) carry a 1-byte version */
        printf("Unsupported version %d for logcode 0x%04X, decode failed, skipped\n",
               logcode < 0xB800 ? version_4B & 0xFF : version_4B, logcode);
        return 0;
    }
    decode_fail_env_set = 1;
    set_packet_end(packet_end > 0 ? packet_end : INT_MAX);
    rc = decode_packet(hex_data, file_size, msg_index, index_in, time_in_us_total, crc_check, check_format, pkt_type, msg_len, version_4B);
    decode_fail_env_set = 0;
    set_packet_end(INT_MAX);
    return rc;
}
