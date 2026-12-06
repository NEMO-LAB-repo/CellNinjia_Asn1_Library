#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "Metadata_Header_cb_dcall.h"

// Returns -1 when the msg could not be decoded: the msg is reported and skipped, and the caller can go on with the next one
int S_D_V_decode(uint8_t *hex_data, size_t file_size, int msg_index, int *index_in, uint64_t time_in_us_total, int crc_check, int check_format, int pkt_type, int msg_len, int version_4B);

// A decoder calls DECODE_FAIL_RETURN() instead of exit() when a field fails to decode:
// it marks the current msg as failed and returns from the decoder, so S_D_V_decode can skip it
void mark_decode_failed(void);
#define DECODE_FAIL_RETURN() do { mark_decode_failed(); return; } while (0)

long get_file_size(const char *filename);
int get_item_id(int type_id);
int get_equip_id(int type_id);
char* generate_cfg(const char* msgtype_list[], int logcode_num);
void decode_header(const char *output_frame, int start_index, uint64_t *msg_header);
const char* map_index_msgtype(int index);
int map_msgtype_index(const char* msgtype);

//LTE
void decode_LTE_RLC_DL_AM_Control_PDU_v48(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_PDCP_DL_Data_PDU_v53(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_PDCP_UL_Delay_Statistics_v56(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_RRC_Supported_CA_Combos_v41(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_LL1_Serving_Cell_Measurement_Results_v21(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_LL1_PCFICH_Decoding_Results_v161(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_LL1_RACH_TX_Report_v161(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Random_Access_Request_MSG1_Report_v40(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Random_Access_Response_MSG2_Report_v24(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_UE_Identification_Message_MSG3_Report_v40(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_Contention_Resolution_Message_MSG4_Report_v1(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_DCI_Information_Report_v49(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_DCI_Information_Report_v48(uint8_t *hex_data, size_t length, int *index, uint64_t time_in_us_total, uint16_t logcode);
void decode_LTE_ML1_GM_TX_Report_v49(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_S_Criteria_Check_Procedure_v1(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Idle_Measurement_Request_v1(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Serving_Cell_Measurements_And_Evaluation_v5(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Intra_Frequency_Cell_Reselection_Payload_v1(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_CA_Metrics_Log_Packet_v50(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_AdvRx_IC_Cell_List_v54(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Cell_Measurement_Results_v41(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Serving_Cell_Information_v2(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_Common_DC_Offset_v49(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_ML1_PDSCH_Stat_Indication_v48(uint8_t *hex_data, size_t length, int *index, uint64_t time_in_us_total, uint16_t logcode);
void decode_LTE_RRC_OTA_Packet_v16_1_0(uint8_t *hex_data, size_t length, int *index);
void decode_LTE_MAC_UL_Transport_Block(uint8_t *hex_data, size_t length, int *index, uint64_t time_in_us_total, uint16_t logcode); // compiled in, not yet registered in host.c

//5G
void decode_NR5G_NAS_SM5G_Plain_OTA_Outgoing_Msg_v1(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_NAS_MM5G_State_v1(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_NAS_Plain_Message_Container_v1(uint8_t *hex_data, size_t length, int *index, int msg_len);
void decode_NR5G_NAS_MM5G_NSSAI_Info_v1(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_MIB_Info_v1(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_Serving_Cell_Info_v4(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_Configuration_Info_v8(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_Supported_CA_Combos_v7(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_PDCP_DL_Data_Pdu_v6(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_PDCP_DL_Rbs_Stats_v5(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_L2_DL_Config_v5(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RLC_DL_Stats_v196608(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RLC_DL_Status_PDU_v1(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_L2_DL_DATA_PDU_v6(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_PDCP_UL_Stats_v9(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_PDCP_UL_Control_Pdu_v196609(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RLC_UL_Stats_v4(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_L2_UL_Config_v5(uint8_t *hex_data, size_t length, int *index);

void decode_NR5G_L2_UL_TB_v4(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_L2_UL_TB_v196616(uint8_t *hex_data, size_t length, int *index);

void decode_NR5G_L2_UL_BSR_v196611(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_UL_TB_Stats_v196609(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_DCI_Info_v196617(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_DCI_Info_v131077(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_DL_TB_Report_v3(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_PDSCH_Status_v5(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_PDSCH_Status_v196611(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_PDSCH_Stats_v196608(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_RACH_Trigger_v196615(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_CDRX_Events_Info_v131073(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_UCI_Information_v2(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_UCI_Information_v196608(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_UCI_Payload_Information_v196608(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_Flow_Control_v131073(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_CSF_Report_v131073(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_CSF_Report_v196613(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_ML1_Searcher_Measurement_Database_Update_Ext_v131073(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_OTA_Packet_v1660(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RRC_OTA_Packet_v1720(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_RACH_Attempt_v196616(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RLC_UL_Status_PDU_v196608(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_ML1_Searcher_Conn_Eval_v131075(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_RLC_UL_Status_PDU_v196609(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_ML1_Antenna_Switch_Diversity_v131074(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_LL1_FW_Serving_FTL_v7(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_ML1_Search_HO_Acq_Confirm_v131079(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_L2_UL_Data_PDU_v196611(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_LL1_FW_RX_Control_AGC_v131072(uint8_t *hex_data, size_t length, int *index);
void decode_NR5G_MAC_UL_Physical_Channel_Schedule_Report_v196623(uint8_t *hex_data, size_t length, int *index);

// waiting
void decode_NAS_800_v1(uint8_t *hex_data, size_t length, int *index, int msg_len, uint64_t time_in_us_total);
void decode_NAS_80A_v1(uint8_t *hex_data, size_t length, int *index, int msg_len, uint64_t time_in_us_total);


#ifdef __cplusplus
}
#endif