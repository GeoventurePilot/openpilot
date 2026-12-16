#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2634057862324421207) {
   out_2634057862324421207[0] = delta_x[0] + nom_x[0];
   out_2634057862324421207[1] = delta_x[1] + nom_x[1];
   out_2634057862324421207[2] = delta_x[2] + nom_x[2];
   out_2634057862324421207[3] = delta_x[3] + nom_x[3];
   out_2634057862324421207[4] = delta_x[4] + nom_x[4];
   out_2634057862324421207[5] = delta_x[5] + nom_x[5];
   out_2634057862324421207[6] = delta_x[6] + nom_x[6];
   out_2634057862324421207[7] = delta_x[7] + nom_x[7];
   out_2634057862324421207[8] = delta_x[8] + nom_x[8];
   out_2634057862324421207[9] = delta_x[9] + nom_x[9];
   out_2634057862324421207[10] = delta_x[10] + nom_x[10];
   out_2634057862324421207[11] = delta_x[11] + nom_x[11];
   out_2634057862324421207[12] = delta_x[12] + nom_x[12];
   out_2634057862324421207[13] = delta_x[13] + nom_x[13];
   out_2634057862324421207[14] = delta_x[14] + nom_x[14];
   out_2634057862324421207[15] = delta_x[15] + nom_x[15];
   out_2634057862324421207[16] = delta_x[16] + nom_x[16];
   out_2634057862324421207[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2192589721163261507) {
   out_2192589721163261507[0] = -nom_x[0] + true_x[0];
   out_2192589721163261507[1] = -nom_x[1] + true_x[1];
   out_2192589721163261507[2] = -nom_x[2] + true_x[2];
   out_2192589721163261507[3] = -nom_x[3] + true_x[3];
   out_2192589721163261507[4] = -nom_x[4] + true_x[4];
   out_2192589721163261507[5] = -nom_x[5] + true_x[5];
   out_2192589721163261507[6] = -nom_x[6] + true_x[6];
   out_2192589721163261507[7] = -nom_x[7] + true_x[7];
   out_2192589721163261507[8] = -nom_x[8] + true_x[8];
   out_2192589721163261507[9] = -nom_x[9] + true_x[9];
   out_2192589721163261507[10] = -nom_x[10] + true_x[10];
   out_2192589721163261507[11] = -nom_x[11] + true_x[11];
   out_2192589721163261507[12] = -nom_x[12] + true_x[12];
   out_2192589721163261507[13] = -nom_x[13] + true_x[13];
   out_2192589721163261507[14] = -nom_x[14] + true_x[14];
   out_2192589721163261507[15] = -nom_x[15] + true_x[15];
   out_2192589721163261507[16] = -nom_x[16] + true_x[16];
   out_2192589721163261507[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2177775225020230513) {
   out_2177775225020230513[0] = 1.0;
   out_2177775225020230513[1] = 0.0;
   out_2177775225020230513[2] = 0.0;
   out_2177775225020230513[3] = 0.0;
   out_2177775225020230513[4] = 0.0;
   out_2177775225020230513[5] = 0.0;
   out_2177775225020230513[6] = 0.0;
   out_2177775225020230513[7] = 0.0;
   out_2177775225020230513[8] = 0.0;
   out_2177775225020230513[9] = 0.0;
   out_2177775225020230513[10] = 0.0;
   out_2177775225020230513[11] = 0.0;
   out_2177775225020230513[12] = 0.0;
   out_2177775225020230513[13] = 0.0;
   out_2177775225020230513[14] = 0.0;
   out_2177775225020230513[15] = 0.0;
   out_2177775225020230513[16] = 0.0;
   out_2177775225020230513[17] = 0.0;
   out_2177775225020230513[18] = 0.0;
   out_2177775225020230513[19] = 1.0;
   out_2177775225020230513[20] = 0.0;
   out_2177775225020230513[21] = 0.0;
   out_2177775225020230513[22] = 0.0;
   out_2177775225020230513[23] = 0.0;
   out_2177775225020230513[24] = 0.0;
   out_2177775225020230513[25] = 0.0;
   out_2177775225020230513[26] = 0.0;
   out_2177775225020230513[27] = 0.0;
   out_2177775225020230513[28] = 0.0;
   out_2177775225020230513[29] = 0.0;
   out_2177775225020230513[30] = 0.0;
   out_2177775225020230513[31] = 0.0;
   out_2177775225020230513[32] = 0.0;
   out_2177775225020230513[33] = 0.0;
   out_2177775225020230513[34] = 0.0;
   out_2177775225020230513[35] = 0.0;
   out_2177775225020230513[36] = 0.0;
   out_2177775225020230513[37] = 0.0;
   out_2177775225020230513[38] = 1.0;
   out_2177775225020230513[39] = 0.0;
   out_2177775225020230513[40] = 0.0;
   out_2177775225020230513[41] = 0.0;
   out_2177775225020230513[42] = 0.0;
   out_2177775225020230513[43] = 0.0;
   out_2177775225020230513[44] = 0.0;
   out_2177775225020230513[45] = 0.0;
   out_2177775225020230513[46] = 0.0;
   out_2177775225020230513[47] = 0.0;
   out_2177775225020230513[48] = 0.0;
   out_2177775225020230513[49] = 0.0;
   out_2177775225020230513[50] = 0.0;
   out_2177775225020230513[51] = 0.0;
   out_2177775225020230513[52] = 0.0;
   out_2177775225020230513[53] = 0.0;
   out_2177775225020230513[54] = 0.0;
   out_2177775225020230513[55] = 0.0;
   out_2177775225020230513[56] = 0.0;
   out_2177775225020230513[57] = 1.0;
   out_2177775225020230513[58] = 0.0;
   out_2177775225020230513[59] = 0.0;
   out_2177775225020230513[60] = 0.0;
   out_2177775225020230513[61] = 0.0;
   out_2177775225020230513[62] = 0.0;
   out_2177775225020230513[63] = 0.0;
   out_2177775225020230513[64] = 0.0;
   out_2177775225020230513[65] = 0.0;
   out_2177775225020230513[66] = 0.0;
   out_2177775225020230513[67] = 0.0;
   out_2177775225020230513[68] = 0.0;
   out_2177775225020230513[69] = 0.0;
   out_2177775225020230513[70] = 0.0;
   out_2177775225020230513[71] = 0.0;
   out_2177775225020230513[72] = 0.0;
   out_2177775225020230513[73] = 0.0;
   out_2177775225020230513[74] = 0.0;
   out_2177775225020230513[75] = 0.0;
   out_2177775225020230513[76] = 1.0;
   out_2177775225020230513[77] = 0.0;
   out_2177775225020230513[78] = 0.0;
   out_2177775225020230513[79] = 0.0;
   out_2177775225020230513[80] = 0.0;
   out_2177775225020230513[81] = 0.0;
   out_2177775225020230513[82] = 0.0;
   out_2177775225020230513[83] = 0.0;
   out_2177775225020230513[84] = 0.0;
   out_2177775225020230513[85] = 0.0;
   out_2177775225020230513[86] = 0.0;
   out_2177775225020230513[87] = 0.0;
   out_2177775225020230513[88] = 0.0;
   out_2177775225020230513[89] = 0.0;
   out_2177775225020230513[90] = 0.0;
   out_2177775225020230513[91] = 0.0;
   out_2177775225020230513[92] = 0.0;
   out_2177775225020230513[93] = 0.0;
   out_2177775225020230513[94] = 0.0;
   out_2177775225020230513[95] = 1.0;
   out_2177775225020230513[96] = 0.0;
   out_2177775225020230513[97] = 0.0;
   out_2177775225020230513[98] = 0.0;
   out_2177775225020230513[99] = 0.0;
   out_2177775225020230513[100] = 0.0;
   out_2177775225020230513[101] = 0.0;
   out_2177775225020230513[102] = 0.0;
   out_2177775225020230513[103] = 0.0;
   out_2177775225020230513[104] = 0.0;
   out_2177775225020230513[105] = 0.0;
   out_2177775225020230513[106] = 0.0;
   out_2177775225020230513[107] = 0.0;
   out_2177775225020230513[108] = 0.0;
   out_2177775225020230513[109] = 0.0;
   out_2177775225020230513[110] = 0.0;
   out_2177775225020230513[111] = 0.0;
   out_2177775225020230513[112] = 0.0;
   out_2177775225020230513[113] = 0.0;
   out_2177775225020230513[114] = 1.0;
   out_2177775225020230513[115] = 0.0;
   out_2177775225020230513[116] = 0.0;
   out_2177775225020230513[117] = 0.0;
   out_2177775225020230513[118] = 0.0;
   out_2177775225020230513[119] = 0.0;
   out_2177775225020230513[120] = 0.0;
   out_2177775225020230513[121] = 0.0;
   out_2177775225020230513[122] = 0.0;
   out_2177775225020230513[123] = 0.0;
   out_2177775225020230513[124] = 0.0;
   out_2177775225020230513[125] = 0.0;
   out_2177775225020230513[126] = 0.0;
   out_2177775225020230513[127] = 0.0;
   out_2177775225020230513[128] = 0.0;
   out_2177775225020230513[129] = 0.0;
   out_2177775225020230513[130] = 0.0;
   out_2177775225020230513[131] = 0.0;
   out_2177775225020230513[132] = 0.0;
   out_2177775225020230513[133] = 1.0;
   out_2177775225020230513[134] = 0.0;
   out_2177775225020230513[135] = 0.0;
   out_2177775225020230513[136] = 0.0;
   out_2177775225020230513[137] = 0.0;
   out_2177775225020230513[138] = 0.0;
   out_2177775225020230513[139] = 0.0;
   out_2177775225020230513[140] = 0.0;
   out_2177775225020230513[141] = 0.0;
   out_2177775225020230513[142] = 0.0;
   out_2177775225020230513[143] = 0.0;
   out_2177775225020230513[144] = 0.0;
   out_2177775225020230513[145] = 0.0;
   out_2177775225020230513[146] = 0.0;
   out_2177775225020230513[147] = 0.0;
   out_2177775225020230513[148] = 0.0;
   out_2177775225020230513[149] = 0.0;
   out_2177775225020230513[150] = 0.0;
   out_2177775225020230513[151] = 0.0;
   out_2177775225020230513[152] = 1.0;
   out_2177775225020230513[153] = 0.0;
   out_2177775225020230513[154] = 0.0;
   out_2177775225020230513[155] = 0.0;
   out_2177775225020230513[156] = 0.0;
   out_2177775225020230513[157] = 0.0;
   out_2177775225020230513[158] = 0.0;
   out_2177775225020230513[159] = 0.0;
   out_2177775225020230513[160] = 0.0;
   out_2177775225020230513[161] = 0.0;
   out_2177775225020230513[162] = 0.0;
   out_2177775225020230513[163] = 0.0;
   out_2177775225020230513[164] = 0.0;
   out_2177775225020230513[165] = 0.0;
   out_2177775225020230513[166] = 0.0;
   out_2177775225020230513[167] = 0.0;
   out_2177775225020230513[168] = 0.0;
   out_2177775225020230513[169] = 0.0;
   out_2177775225020230513[170] = 0.0;
   out_2177775225020230513[171] = 1.0;
   out_2177775225020230513[172] = 0.0;
   out_2177775225020230513[173] = 0.0;
   out_2177775225020230513[174] = 0.0;
   out_2177775225020230513[175] = 0.0;
   out_2177775225020230513[176] = 0.0;
   out_2177775225020230513[177] = 0.0;
   out_2177775225020230513[178] = 0.0;
   out_2177775225020230513[179] = 0.0;
   out_2177775225020230513[180] = 0.0;
   out_2177775225020230513[181] = 0.0;
   out_2177775225020230513[182] = 0.0;
   out_2177775225020230513[183] = 0.0;
   out_2177775225020230513[184] = 0.0;
   out_2177775225020230513[185] = 0.0;
   out_2177775225020230513[186] = 0.0;
   out_2177775225020230513[187] = 0.0;
   out_2177775225020230513[188] = 0.0;
   out_2177775225020230513[189] = 0.0;
   out_2177775225020230513[190] = 1.0;
   out_2177775225020230513[191] = 0.0;
   out_2177775225020230513[192] = 0.0;
   out_2177775225020230513[193] = 0.0;
   out_2177775225020230513[194] = 0.0;
   out_2177775225020230513[195] = 0.0;
   out_2177775225020230513[196] = 0.0;
   out_2177775225020230513[197] = 0.0;
   out_2177775225020230513[198] = 0.0;
   out_2177775225020230513[199] = 0.0;
   out_2177775225020230513[200] = 0.0;
   out_2177775225020230513[201] = 0.0;
   out_2177775225020230513[202] = 0.0;
   out_2177775225020230513[203] = 0.0;
   out_2177775225020230513[204] = 0.0;
   out_2177775225020230513[205] = 0.0;
   out_2177775225020230513[206] = 0.0;
   out_2177775225020230513[207] = 0.0;
   out_2177775225020230513[208] = 0.0;
   out_2177775225020230513[209] = 1.0;
   out_2177775225020230513[210] = 0.0;
   out_2177775225020230513[211] = 0.0;
   out_2177775225020230513[212] = 0.0;
   out_2177775225020230513[213] = 0.0;
   out_2177775225020230513[214] = 0.0;
   out_2177775225020230513[215] = 0.0;
   out_2177775225020230513[216] = 0.0;
   out_2177775225020230513[217] = 0.0;
   out_2177775225020230513[218] = 0.0;
   out_2177775225020230513[219] = 0.0;
   out_2177775225020230513[220] = 0.0;
   out_2177775225020230513[221] = 0.0;
   out_2177775225020230513[222] = 0.0;
   out_2177775225020230513[223] = 0.0;
   out_2177775225020230513[224] = 0.0;
   out_2177775225020230513[225] = 0.0;
   out_2177775225020230513[226] = 0.0;
   out_2177775225020230513[227] = 0.0;
   out_2177775225020230513[228] = 1.0;
   out_2177775225020230513[229] = 0.0;
   out_2177775225020230513[230] = 0.0;
   out_2177775225020230513[231] = 0.0;
   out_2177775225020230513[232] = 0.0;
   out_2177775225020230513[233] = 0.0;
   out_2177775225020230513[234] = 0.0;
   out_2177775225020230513[235] = 0.0;
   out_2177775225020230513[236] = 0.0;
   out_2177775225020230513[237] = 0.0;
   out_2177775225020230513[238] = 0.0;
   out_2177775225020230513[239] = 0.0;
   out_2177775225020230513[240] = 0.0;
   out_2177775225020230513[241] = 0.0;
   out_2177775225020230513[242] = 0.0;
   out_2177775225020230513[243] = 0.0;
   out_2177775225020230513[244] = 0.0;
   out_2177775225020230513[245] = 0.0;
   out_2177775225020230513[246] = 0.0;
   out_2177775225020230513[247] = 1.0;
   out_2177775225020230513[248] = 0.0;
   out_2177775225020230513[249] = 0.0;
   out_2177775225020230513[250] = 0.0;
   out_2177775225020230513[251] = 0.0;
   out_2177775225020230513[252] = 0.0;
   out_2177775225020230513[253] = 0.0;
   out_2177775225020230513[254] = 0.0;
   out_2177775225020230513[255] = 0.0;
   out_2177775225020230513[256] = 0.0;
   out_2177775225020230513[257] = 0.0;
   out_2177775225020230513[258] = 0.0;
   out_2177775225020230513[259] = 0.0;
   out_2177775225020230513[260] = 0.0;
   out_2177775225020230513[261] = 0.0;
   out_2177775225020230513[262] = 0.0;
   out_2177775225020230513[263] = 0.0;
   out_2177775225020230513[264] = 0.0;
   out_2177775225020230513[265] = 0.0;
   out_2177775225020230513[266] = 1.0;
   out_2177775225020230513[267] = 0.0;
   out_2177775225020230513[268] = 0.0;
   out_2177775225020230513[269] = 0.0;
   out_2177775225020230513[270] = 0.0;
   out_2177775225020230513[271] = 0.0;
   out_2177775225020230513[272] = 0.0;
   out_2177775225020230513[273] = 0.0;
   out_2177775225020230513[274] = 0.0;
   out_2177775225020230513[275] = 0.0;
   out_2177775225020230513[276] = 0.0;
   out_2177775225020230513[277] = 0.0;
   out_2177775225020230513[278] = 0.0;
   out_2177775225020230513[279] = 0.0;
   out_2177775225020230513[280] = 0.0;
   out_2177775225020230513[281] = 0.0;
   out_2177775225020230513[282] = 0.0;
   out_2177775225020230513[283] = 0.0;
   out_2177775225020230513[284] = 0.0;
   out_2177775225020230513[285] = 1.0;
   out_2177775225020230513[286] = 0.0;
   out_2177775225020230513[287] = 0.0;
   out_2177775225020230513[288] = 0.0;
   out_2177775225020230513[289] = 0.0;
   out_2177775225020230513[290] = 0.0;
   out_2177775225020230513[291] = 0.0;
   out_2177775225020230513[292] = 0.0;
   out_2177775225020230513[293] = 0.0;
   out_2177775225020230513[294] = 0.0;
   out_2177775225020230513[295] = 0.0;
   out_2177775225020230513[296] = 0.0;
   out_2177775225020230513[297] = 0.0;
   out_2177775225020230513[298] = 0.0;
   out_2177775225020230513[299] = 0.0;
   out_2177775225020230513[300] = 0.0;
   out_2177775225020230513[301] = 0.0;
   out_2177775225020230513[302] = 0.0;
   out_2177775225020230513[303] = 0.0;
   out_2177775225020230513[304] = 1.0;
   out_2177775225020230513[305] = 0.0;
   out_2177775225020230513[306] = 0.0;
   out_2177775225020230513[307] = 0.0;
   out_2177775225020230513[308] = 0.0;
   out_2177775225020230513[309] = 0.0;
   out_2177775225020230513[310] = 0.0;
   out_2177775225020230513[311] = 0.0;
   out_2177775225020230513[312] = 0.0;
   out_2177775225020230513[313] = 0.0;
   out_2177775225020230513[314] = 0.0;
   out_2177775225020230513[315] = 0.0;
   out_2177775225020230513[316] = 0.0;
   out_2177775225020230513[317] = 0.0;
   out_2177775225020230513[318] = 0.0;
   out_2177775225020230513[319] = 0.0;
   out_2177775225020230513[320] = 0.0;
   out_2177775225020230513[321] = 0.0;
   out_2177775225020230513[322] = 0.0;
   out_2177775225020230513[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7657822498558343547) {
   out_7657822498558343547[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7657822498558343547[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7657822498558343547[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7657822498558343547[3] = dt*state[12] + state[3];
   out_7657822498558343547[4] = dt*state[13] + state[4];
   out_7657822498558343547[5] = dt*state[14] + state[5];
   out_7657822498558343547[6] = state[6];
   out_7657822498558343547[7] = state[7];
   out_7657822498558343547[8] = state[8];
   out_7657822498558343547[9] = state[9];
   out_7657822498558343547[10] = state[10];
   out_7657822498558343547[11] = state[11];
   out_7657822498558343547[12] = state[12];
   out_7657822498558343547[13] = state[13];
   out_7657822498558343547[14] = state[14];
   out_7657822498558343547[15] = state[15];
   out_7657822498558343547[16] = state[16];
   out_7657822498558343547[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2822772815288713911) {
   out_2822772815288713911[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2822772815288713911[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2822772815288713911[2] = 0;
   out_2822772815288713911[3] = 0;
   out_2822772815288713911[4] = 0;
   out_2822772815288713911[5] = 0;
   out_2822772815288713911[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2822772815288713911[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2822772815288713911[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2822772815288713911[9] = 0;
   out_2822772815288713911[10] = 0;
   out_2822772815288713911[11] = 0;
   out_2822772815288713911[12] = 0;
   out_2822772815288713911[13] = 0;
   out_2822772815288713911[14] = 0;
   out_2822772815288713911[15] = 0;
   out_2822772815288713911[16] = 0;
   out_2822772815288713911[17] = 0;
   out_2822772815288713911[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2822772815288713911[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2822772815288713911[20] = 0;
   out_2822772815288713911[21] = 0;
   out_2822772815288713911[22] = 0;
   out_2822772815288713911[23] = 0;
   out_2822772815288713911[24] = 0;
   out_2822772815288713911[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2822772815288713911[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2822772815288713911[27] = 0;
   out_2822772815288713911[28] = 0;
   out_2822772815288713911[29] = 0;
   out_2822772815288713911[30] = 0;
   out_2822772815288713911[31] = 0;
   out_2822772815288713911[32] = 0;
   out_2822772815288713911[33] = 0;
   out_2822772815288713911[34] = 0;
   out_2822772815288713911[35] = 0;
   out_2822772815288713911[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2822772815288713911[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2822772815288713911[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2822772815288713911[39] = 0;
   out_2822772815288713911[40] = 0;
   out_2822772815288713911[41] = 0;
   out_2822772815288713911[42] = 0;
   out_2822772815288713911[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2822772815288713911[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2822772815288713911[45] = 0;
   out_2822772815288713911[46] = 0;
   out_2822772815288713911[47] = 0;
   out_2822772815288713911[48] = 0;
   out_2822772815288713911[49] = 0;
   out_2822772815288713911[50] = 0;
   out_2822772815288713911[51] = 0;
   out_2822772815288713911[52] = 0;
   out_2822772815288713911[53] = 0;
   out_2822772815288713911[54] = 0;
   out_2822772815288713911[55] = 0;
   out_2822772815288713911[56] = 0;
   out_2822772815288713911[57] = 1;
   out_2822772815288713911[58] = 0;
   out_2822772815288713911[59] = 0;
   out_2822772815288713911[60] = 0;
   out_2822772815288713911[61] = 0;
   out_2822772815288713911[62] = 0;
   out_2822772815288713911[63] = 0;
   out_2822772815288713911[64] = 0;
   out_2822772815288713911[65] = 0;
   out_2822772815288713911[66] = dt;
   out_2822772815288713911[67] = 0;
   out_2822772815288713911[68] = 0;
   out_2822772815288713911[69] = 0;
   out_2822772815288713911[70] = 0;
   out_2822772815288713911[71] = 0;
   out_2822772815288713911[72] = 0;
   out_2822772815288713911[73] = 0;
   out_2822772815288713911[74] = 0;
   out_2822772815288713911[75] = 0;
   out_2822772815288713911[76] = 1;
   out_2822772815288713911[77] = 0;
   out_2822772815288713911[78] = 0;
   out_2822772815288713911[79] = 0;
   out_2822772815288713911[80] = 0;
   out_2822772815288713911[81] = 0;
   out_2822772815288713911[82] = 0;
   out_2822772815288713911[83] = 0;
   out_2822772815288713911[84] = 0;
   out_2822772815288713911[85] = dt;
   out_2822772815288713911[86] = 0;
   out_2822772815288713911[87] = 0;
   out_2822772815288713911[88] = 0;
   out_2822772815288713911[89] = 0;
   out_2822772815288713911[90] = 0;
   out_2822772815288713911[91] = 0;
   out_2822772815288713911[92] = 0;
   out_2822772815288713911[93] = 0;
   out_2822772815288713911[94] = 0;
   out_2822772815288713911[95] = 1;
   out_2822772815288713911[96] = 0;
   out_2822772815288713911[97] = 0;
   out_2822772815288713911[98] = 0;
   out_2822772815288713911[99] = 0;
   out_2822772815288713911[100] = 0;
   out_2822772815288713911[101] = 0;
   out_2822772815288713911[102] = 0;
   out_2822772815288713911[103] = 0;
   out_2822772815288713911[104] = dt;
   out_2822772815288713911[105] = 0;
   out_2822772815288713911[106] = 0;
   out_2822772815288713911[107] = 0;
   out_2822772815288713911[108] = 0;
   out_2822772815288713911[109] = 0;
   out_2822772815288713911[110] = 0;
   out_2822772815288713911[111] = 0;
   out_2822772815288713911[112] = 0;
   out_2822772815288713911[113] = 0;
   out_2822772815288713911[114] = 1;
   out_2822772815288713911[115] = 0;
   out_2822772815288713911[116] = 0;
   out_2822772815288713911[117] = 0;
   out_2822772815288713911[118] = 0;
   out_2822772815288713911[119] = 0;
   out_2822772815288713911[120] = 0;
   out_2822772815288713911[121] = 0;
   out_2822772815288713911[122] = 0;
   out_2822772815288713911[123] = 0;
   out_2822772815288713911[124] = 0;
   out_2822772815288713911[125] = 0;
   out_2822772815288713911[126] = 0;
   out_2822772815288713911[127] = 0;
   out_2822772815288713911[128] = 0;
   out_2822772815288713911[129] = 0;
   out_2822772815288713911[130] = 0;
   out_2822772815288713911[131] = 0;
   out_2822772815288713911[132] = 0;
   out_2822772815288713911[133] = 1;
   out_2822772815288713911[134] = 0;
   out_2822772815288713911[135] = 0;
   out_2822772815288713911[136] = 0;
   out_2822772815288713911[137] = 0;
   out_2822772815288713911[138] = 0;
   out_2822772815288713911[139] = 0;
   out_2822772815288713911[140] = 0;
   out_2822772815288713911[141] = 0;
   out_2822772815288713911[142] = 0;
   out_2822772815288713911[143] = 0;
   out_2822772815288713911[144] = 0;
   out_2822772815288713911[145] = 0;
   out_2822772815288713911[146] = 0;
   out_2822772815288713911[147] = 0;
   out_2822772815288713911[148] = 0;
   out_2822772815288713911[149] = 0;
   out_2822772815288713911[150] = 0;
   out_2822772815288713911[151] = 0;
   out_2822772815288713911[152] = 1;
   out_2822772815288713911[153] = 0;
   out_2822772815288713911[154] = 0;
   out_2822772815288713911[155] = 0;
   out_2822772815288713911[156] = 0;
   out_2822772815288713911[157] = 0;
   out_2822772815288713911[158] = 0;
   out_2822772815288713911[159] = 0;
   out_2822772815288713911[160] = 0;
   out_2822772815288713911[161] = 0;
   out_2822772815288713911[162] = 0;
   out_2822772815288713911[163] = 0;
   out_2822772815288713911[164] = 0;
   out_2822772815288713911[165] = 0;
   out_2822772815288713911[166] = 0;
   out_2822772815288713911[167] = 0;
   out_2822772815288713911[168] = 0;
   out_2822772815288713911[169] = 0;
   out_2822772815288713911[170] = 0;
   out_2822772815288713911[171] = 1;
   out_2822772815288713911[172] = 0;
   out_2822772815288713911[173] = 0;
   out_2822772815288713911[174] = 0;
   out_2822772815288713911[175] = 0;
   out_2822772815288713911[176] = 0;
   out_2822772815288713911[177] = 0;
   out_2822772815288713911[178] = 0;
   out_2822772815288713911[179] = 0;
   out_2822772815288713911[180] = 0;
   out_2822772815288713911[181] = 0;
   out_2822772815288713911[182] = 0;
   out_2822772815288713911[183] = 0;
   out_2822772815288713911[184] = 0;
   out_2822772815288713911[185] = 0;
   out_2822772815288713911[186] = 0;
   out_2822772815288713911[187] = 0;
   out_2822772815288713911[188] = 0;
   out_2822772815288713911[189] = 0;
   out_2822772815288713911[190] = 1;
   out_2822772815288713911[191] = 0;
   out_2822772815288713911[192] = 0;
   out_2822772815288713911[193] = 0;
   out_2822772815288713911[194] = 0;
   out_2822772815288713911[195] = 0;
   out_2822772815288713911[196] = 0;
   out_2822772815288713911[197] = 0;
   out_2822772815288713911[198] = 0;
   out_2822772815288713911[199] = 0;
   out_2822772815288713911[200] = 0;
   out_2822772815288713911[201] = 0;
   out_2822772815288713911[202] = 0;
   out_2822772815288713911[203] = 0;
   out_2822772815288713911[204] = 0;
   out_2822772815288713911[205] = 0;
   out_2822772815288713911[206] = 0;
   out_2822772815288713911[207] = 0;
   out_2822772815288713911[208] = 0;
   out_2822772815288713911[209] = 1;
   out_2822772815288713911[210] = 0;
   out_2822772815288713911[211] = 0;
   out_2822772815288713911[212] = 0;
   out_2822772815288713911[213] = 0;
   out_2822772815288713911[214] = 0;
   out_2822772815288713911[215] = 0;
   out_2822772815288713911[216] = 0;
   out_2822772815288713911[217] = 0;
   out_2822772815288713911[218] = 0;
   out_2822772815288713911[219] = 0;
   out_2822772815288713911[220] = 0;
   out_2822772815288713911[221] = 0;
   out_2822772815288713911[222] = 0;
   out_2822772815288713911[223] = 0;
   out_2822772815288713911[224] = 0;
   out_2822772815288713911[225] = 0;
   out_2822772815288713911[226] = 0;
   out_2822772815288713911[227] = 0;
   out_2822772815288713911[228] = 1;
   out_2822772815288713911[229] = 0;
   out_2822772815288713911[230] = 0;
   out_2822772815288713911[231] = 0;
   out_2822772815288713911[232] = 0;
   out_2822772815288713911[233] = 0;
   out_2822772815288713911[234] = 0;
   out_2822772815288713911[235] = 0;
   out_2822772815288713911[236] = 0;
   out_2822772815288713911[237] = 0;
   out_2822772815288713911[238] = 0;
   out_2822772815288713911[239] = 0;
   out_2822772815288713911[240] = 0;
   out_2822772815288713911[241] = 0;
   out_2822772815288713911[242] = 0;
   out_2822772815288713911[243] = 0;
   out_2822772815288713911[244] = 0;
   out_2822772815288713911[245] = 0;
   out_2822772815288713911[246] = 0;
   out_2822772815288713911[247] = 1;
   out_2822772815288713911[248] = 0;
   out_2822772815288713911[249] = 0;
   out_2822772815288713911[250] = 0;
   out_2822772815288713911[251] = 0;
   out_2822772815288713911[252] = 0;
   out_2822772815288713911[253] = 0;
   out_2822772815288713911[254] = 0;
   out_2822772815288713911[255] = 0;
   out_2822772815288713911[256] = 0;
   out_2822772815288713911[257] = 0;
   out_2822772815288713911[258] = 0;
   out_2822772815288713911[259] = 0;
   out_2822772815288713911[260] = 0;
   out_2822772815288713911[261] = 0;
   out_2822772815288713911[262] = 0;
   out_2822772815288713911[263] = 0;
   out_2822772815288713911[264] = 0;
   out_2822772815288713911[265] = 0;
   out_2822772815288713911[266] = 1;
   out_2822772815288713911[267] = 0;
   out_2822772815288713911[268] = 0;
   out_2822772815288713911[269] = 0;
   out_2822772815288713911[270] = 0;
   out_2822772815288713911[271] = 0;
   out_2822772815288713911[272] = 0;
   out_2822772815288713911[273] = 0;
   out_2822772815288713911[274] = 0;
   out_2822772815288713911[275] = 0;
   out_2822772815288713911[276] = 0;
   out_2822772815288713911[277] = 0;
   out_2822772815288713911[278] = 0;
   out_2822772815288713911[279] = 0;
   out_2822772815288713911[280] = 0;
   out_2822772815288713911[281] = 0;
   out_2822772815288713911[282] = 0;
   out_2822772815288713911[283] = 0;
   out_2822772815288713911[284] = 0;
   out_2822772815288713911[285] = 1;
   out_2822772815288713911[286] = 0;
   out_2822772815288713911[287] = 0;
   out_2822772815288713911[288] = 0;
   out_2822772815288713911[289] = 0;
   out_2822772815288713911[290] = 0;
   out_2822772815288713911[291] = 0;
   out_2822772815288713911[292] = 0;
   out_2822772815288713911[293] = 0;
   out_2822772815288713911[294] = 0;
   out_2822772815288713911[295] = 0;
   out_2822772815288713911[296] = 0;
   out_2822772815288713911[297] = 0;
   out_2822772815288713911[298] = 0;
   out_2822772815288713911[299] = 0;
   out_2822772815288713911[300] = 0;
   out_2822772815288713911[301] = 0;
   out_2822772815288713911[302] = 0;
   out_2822772815288713911[303] = 0;
   out_2822772815288713911[304] = 1;
   out_2822772815288713911[305] = 0;
   out_2822772815288713911[306] = 0;
   out_2822772815288713911[307] = 0;
   out_2822772815288713911[308] = 0;
   out_2822772815288713911[309] = 0;
   out_2822772815288713911[310] = 0;
   out_2822772815288713911[311] = 0;
   out_2822772815288713911[312] = 0;
   out_2822772815288713911[313] = 0;
   out_2822772815288713911[314] = 0;
   out_2822772815288713911[315] = 0;
   out_2822772815288713911[316] = 0;
   out_2822772815288713911[317] = 0;
   out_2822772815288713911[318] = 0;
   out_2822772815288713911[319] = 0;
   out_2822772815288713911[320] = 0;
   out_2822772815288713911[321] = 0;
   out_2822772815288713911[322] = 0;
   out_2822772815288713911[323] = 1;
}
void h_4(double *state, double *unused, double *out_8451014163577385542) {
   out_8451014163577385542[0] = state[6] + state[9];
   out_8451014163577385542[1] = state[7] + state[10];
   out_8451014163577385542[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7330293610059311248) {
   out_7330293610059311248[0] = 0;
   out_7330293610059311248[1] = 0;
   out_7330293610059311248[2] = 0;
   out_7330293610059311248[3] = 0;
   out_7330293610059311248[4] = 0;
   out_7330293610059311248[5] = 0;
   out_7330293610059311248[6] = 1;
   out_7330293610059311248[7] = 0;
   out_7330293610059311248[8] = 0;
   out_7330293610059311248[9] = 1;
   out_7330293610059311248[10] = 0;
   out_7330293610059311248[11] = 0;
   out_7330293610059311248[12] = 0;
   out_7330293610059311248[13] = 0;
   out_7330293610059311248[14] = 0;
   out_7330293610059311248[15] = 0;
   out_7330293610059311248[16] = 0;
   out_7330293610059311248[17] = 0;
   out_7330293610059311248[18] = 0;
   out_7330293610059311248[19] = 0;
   out_7330293610059311248[20] = 0;
   out_7330293610059311248[21] = 0;
   out_7330293610059311248[22] = 0;
   out_7330293610059311248[23] = 0;
   out_7330293610059311248[24] = 0;
   out_7330293610059311248[25] = 1;
   out_7330293610059311248[26] = 0;
   out_7330293610059311248[27] = 0;
   out_7330293610059311248[28] = 1;
   out_7330293610059311248[29] = 0;
   out_7330293610059311248[30] = 0;
   out_7330293610059311248[31] = 0;
   out_7330293610059311248[32] = 0;
   out_7330293610059311248[33] = 0;
   out_7330293610059311248[34] = 0;
   out_7330293610059311248[35] = 0;
   out_7330293610059311248[36] = 0;
   out_7330293610059311248[37] = 0;
   out_7330293610059311248[38] = 0;
   out_7330293610059311248[39] = 0;
   out_7330293610059311248[40] = 0;
   out_7330293610059311248[41] = 0;
   out_7330293610059311248[42] = 0;
   out_7330293610059311248[43] = 0;
   out_7330293610059311248[44] = 1;
   out_7330293610059311248[45] = 0;
   out_7330293610059311248[46] = 0;
   out_7330293610059311248[47] = 1;
   out_7330293610059311248[48] = 0;
   out_7330293610059311248[49] = 0;
   out_7330293610059311248[50] = 0;
   out_7330293610059311248[51] = 0;
   out_7330293610059311248[52] = 0;
   out_7330293610059311248[53] = 0;
}
void h_10(double *state, double *unused, double *out_190577203956891098) {
   out_190577203956891098[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_190577203956891098[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_190577203956891098[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2598599407932346485) {
   out_2598599407932346485[0] = 0;
   out_2598599407932346485[1] = 9.8100000000000005*cos(state[1]);
   out_2598599407932346485[2] = 0;
   out_2598599407932346485[3] = 0;
   out_2598599407932346485[4] = -state[8];
   out_2598599407932346485[5] = state[7];
   out_2598599407932346485[6] = 0;
   out_2598599407932346485[7] = state[5];
   out_2598599407932346485[8] = -state[4];
   out_2598599407932346485[9] = 0;
   out_2598599407932346485[10] = 0;
   out_2598599407932346485[11] = 0;
   out_2598599407932346485[12] = 1;
   out_2598599407932346485[13] = 0;
   out_2598599407932346485[14] = 0;
   out_2598599407932346485[15] = 1;
   out_2598599407932346485[16] = 0;
   out_2598599407932346485[17] = 0;
   out_2598599407932346485[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2598599407932346485[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2598599407932346485[20] = 0;
   out_2598599407932346485[21] = state[8];
   out_2598599407932346485[22] = 0;
   out_2598599407932346485[23] = -state[6];
   out_2598599407932346485[24] = -state[5];
   out_2598599407932346485[25] = 0;
   out_2598599407932346485[26] = state[3];
   out_2598599407932346485[27] = 0;
   out_2598599407932346485[28] = 0;
   out_2598599407932346485[29] = 0;
   out_2598599407932346485[30] = 0;
   out_2598599407932346485[31] = 1;
   out_2598599407932346485[32] = 0;
   out_2598599407932346485[33] = 0;
   out_2598599407932346485[34] = 1;
   out_2598599407932346485[35] = 0;
   out_2598599407932346485[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2598599407932346485[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2598599407932346485[38] = 0;
   out_2598599407932346485[39] = -state[7];
   out_2598599407932346485[40] = state[6];
   out_2598599407932346485[41] = 0;
   out_2598599407932346485[42] = state[4];
   out_2598599407932346485[43] = -state[3];
   out_2598599407932346485[44] = 0;
   out_2598599407932346485[45] = 0;
   out_2598599407932346485[46] = 0;
   out_2598599407932346485[47] = 0;
   out_2598599407932346485[48] = 0;
   out_2598599407932346485[49] = 0;
   out_2598599407932346485[50] = 1;
   out_2598599407932346485[51] = 0;
   out_2598599407932346485[52] = 0;
   out_2598599407932346485[53] = 1;
}
void h_13(double *state, double *unused, double *out_2961705483555535117) {
   out_2961705483555535117[0] = state[3];
   out_2961705483555535117[1] = state[4];
   out_2961705483555535117[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7904176638317907567) {
   out_7904176638317907567[0] = 0;
   out_7904176638317907567[1] = 0;
   out_7904176638317907567[2] = 0;
   out_7904176638317907567[3] = 1;
   out_7904176638317907567[4] = 0;
   out_7904176638317907567[5] = 0;
   out_7904176638317907567[6] = 0;
   out_7904176638317907567[7] = 0;
   out_7904176638317907567[8] = 0;
   out_7904176638317907567[9] = 0;
   out_7904176638317907567[10] = 0;
   out_7904176638317907567[11] = 0;
   out_7904176638317907567[12] = 0;
   out_7904176638317907567[13] = 0;
   out_7904176638317907567[14] = 0;
   out_7904176638317907567[15] = 0;
   out_7904176638317907567[16] = 0;
   out_7904176638317907567[17] = 0;
   out_7904176638317907567[18] = 0;
   out_7904176638317907567[19] = 0;
   out_7904176638317907567[20] = 0;
   out_7904176638317907567[21] = 0;
   out_7904176638317907567[22] = 1;
   out_7904176638317907567[23] = 0;
   out_7904176638317907567[24] = 0;
   out_7904176638317907567[25] = 0;
   out_7904176638317907567[26] = 0;
   out_7904176638317907567[27] = 0;
   out_7904176638317907567[28] = 0;
   out_7904176638317907567[29] = 0;
   out_7904176638317907567[30] = 0;
   out_7904176638317907567[31] = 0;
   out_7904176638317907567[32] = 0;
   out_7904176638317907567[33] = 0;
   out_7904176638317907567[34] = 0;
   out_7904176638317907567[35] = 0;
   out_7904176638317907567[36] = 0;
   out_7904176638317907567[37] = 0;
   out_7904176638317907567[38] = 0;
   out_7904176638317907567[39] = 0;
   out_7904176638317907567[40] = 0;
   out_7904176638317907567[41] = 1;
   out_7904176638317907567[42] = 0;
   out_7904176638317907567[43] = 0;
   out_7904176638317907567[44] = 0;
   out_7904176638317907567[45] = 0;
   out_7904176638317907567[46] = 0;
   out_7904176638317907567[47] = 0;
   out_7904176638317907567[48] = 0;
   out_7904176638317907567[49] = 0;
   out_7904176638317907567[50] = 0;
   out_7904176638317907567[51] = 0;
   out_7904176638317907567[52] = 0;
   out_7904176638317907567[53] = 0;
}
void h_14(double *state, double *unused, double *out_8216742531417718875) {
   out_8216742531417718875[0] = state[6];
   out_8216742531417718875[1] = state[7];
   out_8216742531417718875[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4247505177763938952) {
   out_4247505177763938952[0] = 0;
   out_4247505177763938952[1] = 0;
   out_4247505177763938952[2] = 0;
   out_4247505177763938952[3] = 0;
   out_4247505177763938952[4] = 0;
   out_4247505177763938952[5] = 0;
   out_4247505177763938952[6] = 1;
   out_4247505177763938952[7] = 0;
   out_4247505177763938952[8] = 0;
   out_4247505177763938952[9] = 0;
   out_4247505177763938952[10] = 0;
   out_4247505177763938952[11] = 0;
   out_4247505177763938952[12] = 0;
   out_4247505177763938952[13] = 0;
   out_4247505177763938952[14] = 0;
   out_4247505177763938952[15] = 0;
   out_4247505177763938952[16] = 0;
   out_4247505177763938952[17] = 0;
   out_4247505177763938952[18] = 0;
   out_4247505177763938952[19] = 0;
   out_4247505177763938952[20] = 0;
   out_4247505177763938952[21] = 0;
   out_4247505177763938952[22] = 0;
   out_4247505177763938952[23] = 0;
   out_4247505177763938952[24] = 0;
   out_4247505177763938952[25] = 1;
   out_4247505177763938952[26] = 0;
   out_4247505177763938952[27] = 0;
   out_4247505177763938952[28] = 0;
   out_4247505177763938952[29] = 0;
   out_4247505177763938952[30] = 0;
   out_4247505177763938952[31] = 0;
   out_4247505177763938952[32] = 0;
   out_4247505177763938952[33] = 0;
   out_4247505177763938952[34] = 0;
   out_4247505177763938952[35] = 0;
   out_4247505177763938952[36] = 0;
   out_4247505177763938952[37] = 0;
   out_4247505177763938952[38] = 0;
   out_4247505177763938952[39] = 0;
   out_4247505177763938952[40] = 0;
   out_4247505177763938952[41] = 0;
   out_4247505177763938952[42] = 0;
   out_4247505177763938952[43] = 0;
   out_4247505177763938952[44] = 1;
   out_4247505177763938952[45] = 0;
   out_4247505177763938952[46] = 0;
   out_4247505177763938952[47] = 0;
   out_4247505177763938952[48] = 0;
   out_4247505177763938952[49] = 0;
   out_4247505177763938952[50] = 0;
   out_4247505177763938952[51] = 0;
   out_4247505177763938952[52] = 0;
   out_4247505177763938952[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_2634057862324421207) {
  err_fun(nom_x, delta_x, out_2634057862324421207);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2192589721163261507) {
  inv_err_fun(nom_x, true_x, out_2192589721163261507);
}
void pose_H_mod_fun(double *state, double *out_2177775225020230513) {
  H_mod_fun(state, out_2177775225020230513);
}
void pose_f_fun(double *state, double dt, double *out_7657822498558343547) {
  f_fun(state,  dt, out_7657822498558343547);
}
void pose_F_fun(double *state, double dt, double *out_2822772815288713911) {
  F_fun(state,  dt, out_2822772815288713911);
}
void pose_h_4(double *state, double *unused, double *out_8451014163577385542) {
  h_4(state, unused, out_8451014163577385542);
}
void pose_H_4(double *state, double *unused, double *out_7330293610059311248) {
  H_4(state, unused, out_7330293610059311248);
}
void pose_h_10(double *state, double *unused, double *out_190577203956891098) {
  h_10(state, unused, out_190577203956891098);
}
void pose_H_10(double *state, double *unused, double *out_2598599407932346485) {
  H_10(state, unused, out_2598599407932346485);
}
void pose_h_13(double *state, double *unused, double *out_2961705483555535117) {
  h_13(state, unused, out_2961705483555535117);
}
void pose_H_13(double *state, double *unused, double *out_7904176638317907567) {
  H_13(state, unused, out_7904176638317907567);
}
void pose_h_14(double *state, double *unused, double *out_8216742531417718875) {
  h_14(state, unused, out_8216742531417718875);
}
void pose_H_14(double *state, double *unused, double *out_4247505177763938952) {
  H_14(state, unused, out_4247505177763938952);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
