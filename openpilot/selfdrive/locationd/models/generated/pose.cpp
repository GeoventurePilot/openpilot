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
void err_fun(double *nom_x, double *delta_x, double *out_8452390162825446619) {
   out_8452390162825446619[0] = delta_x[0] + nom_x[0];
   out_8452390162825446619[1] = delta_x[1] + nom_x[1];
   out_8452390162825446619[2] = delta_x[2] + nom_x[2];
   out_8452390162825446619[3] = delta_x[3] + nom_x[3];
   out_8452390162825446619[4] = delta_x[4] + nom_x[4];
   out_8452390162825446619[5] = delta_x[5] + nom_x[5];
   out_8452390162825446619[6] = delta_x[6] + nom_x[6];
   out_8452390162825446619[7] = delta_x[7] + nom_x[7];
   out_8452390162825446619[8] = delta_x[8] + nom_x[8];
   out_8452390162825446619[9] = delta_x[9] + nom_x[9];
   out_8452390162825446619[10] = delta_x[10] + nom_x[10];
   out_8452390162825446619[11] = delta_x[11] + nom_x[11];
   out_8452390162825446619[12] = delta_x[12] + nom_x[12];
   out_8452390162825446619[13] = delta_x[13] + nom_x[13];
   out_8452390162825446619[14] = delta_x[14] + nom_x[14];
   out_8452390162825446619[15] = delta_x[15] + nom_x[15];
   out_8452390162825446619[16] = delta_x[16] + nom_x[16];
   out_8452390162825446619[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1485030758657907699) {
   out_1485030758657907699[0] = -nom_x[0] + true_x[0];
   out_1485030758657907699[1] = -nom_x[1] + true_x[1];
   out_1485030758657907699[2] = -nom_x[2] + true_x[2];
   out_1485030758657907699[3] = -nom_x[3] + true_x[3];
   out_1485030758657907699[4] = -nom_x[4] + true_x[4];
   out_1485030758657907699[5] = -nom_x[5] + true_x[5];
   out_1485030758657907699[6] = -nom_x[6] + true_x[6];
   out_1485030758657907699[7] = -nom_x[7] + true_x[7];
   out_1485030758657907699[8] = -nom_x[8] + true_x[8];
   out_1485030758657907699[9] = -nom_x[9] + true_x[9];
   out_1485030758657907699[10] = -nom_x[10] + true_x[10];
   out_1485030758657907699[11] = -nom_x[11] + true_x[11];
   out_1485030758657907699[12] = -nom_x[12] + true_x[12];
   out_1485030758657907699[13] = -nom_x[13] + true_x[13];
   out_1485030758657907699[14] = -nom_x[14] + true_x[14];
   out_1485030758657907699[15] = -nom_x[15] + true_x[15];
   out_1485030758657907699[16] = -nom_x[16] + true_x[16];
   out_1485030758657907699[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7484872184995062485) {
   out_7484872184995062485[0] = 1.0;
   out_7484872184995062485[1] = 0.0;
   out_7484872184995062485[2] = 0.0;
   out_7484872184995062485[3] = 0.0;
   out_7484872184995062485[4] = 0.0;
   out_7484872184995062485[5] = 0.0;
   out_7484872184995062485[6] = 0.0;
   out_7484872184995062485[7] = 0.0;
   out_7484872184995062485[8] = 0.0;
   out_7484872184995062485[9] = 0.0;
   out_7484872184995062485[10] = 0.0;
   out_7484872184995062485[11] = 0.0;
   out_7484872184995062485[12] = 0.0;
   out_7484872184995062485[13] = 0.0;
   out_7484872184995062485[14] = 0.0;
   out_7484872184995062485[15] = 0.0;
   out_7484872184995062485[16] = 0.0;
   out_7484872184995062485[17] = 0.0;
   out_7484872184995062485[18] = 0.0;
   out_7484872184995062485[19] = 1.0;
   out_7484872184995062485[20] = 0.0;
   out_7484872184995062485[21] = 0.0;
   out_7484872184995062485[22] = 0.0;
   out_7484872184995062485[23] = 0.0;
   out_7484872184995062485[24] = 0.0;
   out_7484872184995062485[25] = 0.0;
   out_7484872184995062485[26] = 0.0;
   out_7484872184995062485[27] = 0.0;
   out_7484872184995062485[28] = 0.0;
   out_7484872184995062485[29] = 0.0;
   out_7484872184995062485[30] = 0.0;
   out_7484872184995062485[31] = 0.0;
   out_7484872184995062485[32] = 0.0;
   out_7484872184995062485[33] = 0.0;
   out_7484872184995062485[34] = 0.0;
   out_7484872184995062485[35] = 0.0;
   out_7484872184995062485[36] = 0.0;
   out_7484872184995062485[37] = 0.0;
   out_7484872184995062485[38] = 1.0;
   out_7484872184995062485[39] = 0.0;
   out_7484872184995062485[40] = 0.0;
   out_7484872184995062485[41] = 0.0;
   out_7484872184995062485[42] = 0.0;
   out_7484872184995062485[43] = 0.0;
   out_7484872184995062485[44] = 0.0;
   out_7484872184995062485[45] = 0.0;
   out_7484872184995062485[46] = 0.0;
   out_7484872184995062485[47] = 0.0;
   out_7484872184995062485[48] = 0.0;
   out_7484872184995062485[49] = 0.0;
   out_7484872184995062485[50] = 0.0;
   out_7484872184995062485[51] = 0.0;
   out_7484872184995062485[52] = 0.0;
   out_7484872184995062485[53] = 0.0;
   out_7484872184995062485[54] = 0.0;
   out_7484872184995062485[55] = 0.0;
   out_7484872184995062485[56] = 0.0;
   out_7484872184995062485[57] = 1.0;
   out_7484872184995062485[58] = 0.0;
   out_7484872184995062485[59] = 0.0;
   out_7484872184995062485[60] = 0.0;
   out_7484872184995062485[61] = 0.0;
   out_7484872184995062485[62] = 0.0;
   out_7484872184995062485[63] = 0.0;
   out_7484872184995062485[64] = 0.0;
   out_7484872184995062485[65] = 0.0;
   out_7484872184995062485[66] = 0.0;
   out_7484872184995062485[67] = 0.0;
   out_7484872184995062485[68] = 0.0;
   out_7484872184995062485[69] = 0.0;
   out_7484872184995062485[70] = 0.0;
   out_7484872184995062485[71] = 0.0;
   out_7484872184995062485[72] = 0.0;
   out_7484872184995062485[73] = 0.0;
   out_7484872184995062485[74] = 0.0;
   out_7484872184995062485[75] = 0.0;
   out_7484872184995062485[76] = 1.0;
   out_7484872184995062485[77] = 0.0;
   out_7484872184995062485[78] = 0.0;
   out_7484872184995062485[79] = 0.0;
   out_7484872184995062485[80] = 0.0;
   out_7484872184995062485[81] = 0.0;
   out_7484872184995062485[82] = 0.0;
   out_7484872184995062485[83] = 0.0;
   out_7484872184995062485[84] = 0.0;
   out_7484872184995062485[85] = 0.0;
   out_7484872184995062485[86] = 0.0;
   out_7484872184995062485[87] = 0.0;
   out_7484872184995062485[88] = 0.0;
   out_7484872184995062485[89] = 0.0;
   out_7484872184995062485[90] = 0.0;
   out_7484872184995062485[91] = 0.0;
   out_7484872184995062485[92] = 0.0;
   out_7484872184995062485[93] = 0.0;
   out_7484872184995062485[94] = 0.0;
   out_7484872184995062485[95] = 1.0;
   out_7484872184995062485[96] = 0.0;
   out_7484872184995062485[97] = 0.0;
   out_7484872184995062485[98] = 0.0;
   out_7484872184995062485[99] = 0.0;
   out_7484872184995062485[100] = 0.0;
   out_7484872184995062485[101] = 0.0;
   out_7484872184995062485[102] = 0.0;
   out_7484872184995062485[103] = 0.0;
   out_7484872184995062485[104] = 0.0;
   out_7484872184995062485[105] = 0.0;
   out_7484872184995062485[106] = 0.0;
   out_7484872184995062485[107] = 0.0;
   out_7484872184995062485[108] = 0.0;
   out_7484872184995062485[109] = 0.0;
   out_7484872184995062485[110] = 0.0;
   out_7484872184995062485[111] = 0.0;
   out_7484872184995062485[112] = 0.0;
   out_7484872184995062485[113] = 0.0;
   out_7484872184995062485[114] = 1.0;
   out_7484872184995062485[115] = 0.0;
   out_7484872184995062485[116] = 0.0;
   out_7484872184995062485[117] = 0.0;
   out_7484872184995062485[118] = 0.0;
   out_7484872184995062485[119] = 0.0;
   out_7484872184995062485[120] = 0.0;
   out_7484872184995062485[121] = 0.0;
   out_7484872184995062485[122] = 0.0;
   out_7484872184995062485[123] = 0.0;
   out_7484872184995062485[124] = 0.0;
   out_7484872184995062485[125] = 0.0;
   out_7484872184995062485[126] = 0.0;
   out_7484872184995062485[127] = 0.0;
   out_7484872184995062485[128] = 0.0;
   out_7484872184995062485[129] = 0.0;
   out_7484872184995062485[130] = 0.0;
   out_7484872184995062485[131] = 0.0;
   out_7484872184995062485[132] = 0.0;
   out_7484872184995062485[133] = 1.0;
   out_7484872184995062485[134] = 0.0;
   out_7484872184995062485[135] = 0.0;
   out_7484872184995062485[136] = 0.0;
   out_7484872184995062485[137] = 0.0;
   out_7484872184995062485[138] = 0.0;
   out_7484872184995062485[139] = 0.0;
   out_7484872184995062485[140] = 0.0;
   out_7484872184995062485[141] = 0.0;
   out_7484872184995062485[142] = 0.0;
   out_7484872184995062485[143] = 0.0;
   out_7484872184995062485[144] = 0.0;
   out_7484872184995062485[145] = 0.0;
   out_7484872184995062485[146] = 0.0;
   out_7484872184995062485[147] = 0.0;
   out_7484872184995062485[148] = 0.0;
   out_7484872184995062485[149] = 0.0;
   out_7484872184995062485[150] = 0.0;
   out_7484872184995062485[151] = 0.0;
   out_7484872184995062485[152] = 1.0;
   out_7484872184995062485[153] = 0.0;
   out_7484872184995062485[154] = 0.0;
   out_7484872184995062485[155] = 0.0;
   out_7484872184995062485[156] = 0.0;
   out_7484872184995062485[157] = 0.0;
   out_7484872184995062485[158] = 0.0;
   out_7484872184995062485[159] = 0.0;
   out_7484872184995062485[160] = 0.0;
   out_7484872184995062485[161] = 0.0;
   out_7484872184995062485[162] = 0.0;
   out_7484872184995062485[163] = 0.0;
   out_7484872184995062485[164] = 0.0;
   out_7484872184995062485[165] = 0.0;
   out_7484872184995062485[166] = 0.0;
   out_7484872184995062485[167] = 0.0;
   out_7484872184995062485[168] = 0.0;
   out_7484872184995062485[169] = 0.0;
   out_7484872184995062485[170] = 0.0;
   out_7484872184995062485[171] = 1.0;
   out_7484872184995062485[172] = 0.0;
   out_7484872184995062485[173] = 0.0;
   out_7484872184995062485[174] = 0.0;
   out_7484872184995062485[175] = 0.0;
   out_7484872184995062485[176] = 0.0;
   out_7484872184995062485[177] = 0.0;
   out_7484872184995062485[178] = 0.0;
   out_7484872184995062485[179] = 0.0;
   out_7484872184995062485[180] = 0.0;
   out_7484872184995062485[181] = 0.0;
   out_7484872184995062485[182] = 0.0;
   out_7484872184995062485[183] = 0.0;
   out_7484872184995062485[184] = 0.0;
   out_7484872184995062485[185] = 0.0;
   out_7484872184995062485[186] = 0.0;
   out_7484872184995062485[187] = 0.0;
   out_7484872184995062485[188] = 0.0;
   out_7484872184995062485[189] = 0.0;
   out_7484872184995062485[190] = 1.0;
   out_7484872184995062485[191] = 0.0;
   out_7484872184995062485[192] = 0.0;
   out_7484872184995062485[193] = 0.0;
   out_7484872184995062485[194] = 0.0;
   out_7484872184995062485[195] = 0.0;
   out_7484872184995062485[196] = 0.0;
   out_7484872184995062485[197] = 0.0;
   out_7484872184995062485[198] = 0.0;
   out_7484872184995062485[199] = 0.0;
   out_7484872184995062485[200] = 0.0;
   out_7484872184995062485[201] = 0.0;
   out_7484872184995062485[202] = 0.0;
   out_7484872184995062485[203] = 0.0;
   out_7484872184995062485[204] = 0.0;
   out_7484872184995062485[205] = 0.0;
   out_7484872184995062485[206] = 0.0;
   out_7484872184995062485[207] = 0.0;
   out_7484872184995062485[208] = 0.0;
   out_7484872184995062485[209] = 1.0;
   out_7484872184995062485[210] = 0.0;
   out_7484872184995062485[211] = 0.0;
   out_7484872184995062485[212] = 0.0;
   out_7484872184995062485[213] = 0.0;
   out_7484872184995062485[214] = 0.0;
   out_7484872184995062485[215] = 0.0;
   out_7484872184995062485[216] = 0.0;
   out_7484872184995062485[217] = 0.0;
   out_7484872184995062485[218] = 0.0;
   out_7484872184995062485[219] = 0.0;
   out_7484872184995062485[220] = 0.0;
   out_7484872184995062485[221] = 0.0;
   out_7484872184995062485[222] = 0.0;
   out_7484872184995062485[223] = 0.0;
   out_7484872184995062485[224] = 0.0;
   out_7484872184995062485[225] = 0.0;
   out_7484872184995062485[226] = 0.0;
   out_7484872184995062485[227] = 0.0;
   out_7484872184995062485[228] = 1.0;
   out_7484872184995062485[229] = 0.0;
   out_7484872184995062485[230] = 0.0;
   out_7484872184995062485[231] = 0.0;
   out_7484872184995062485[232] = 0.0;
   out_7484872184995062485[233] = 0.0;
   out_7484872184995062485[234] = 0.0;
   out_7484872184995062485[235] = 0.0;
   out_7484872184995062485[236] = 0.0;
   out_7484872184995062485[237] = 0.0;
   out_7484872184995062485[238] = 0.0;
   out_7484872184995062485[239] = 0.0;
   out_7484872184995062485[240] = 0.0;
   out_7484872184995062485[241] = 0.0;
   out_7484872184995062485[242] = 0.0;
   out_7484872184995062485[243] = 0.0;
   out_7484872184995062485[244] = 0.0;
   out_7484872184995062485[245] = 0.0;
   out_7484872184995062485[246] = 0.0;
   out_7484872184995062485[247] = 1.0;
   out_7484872184995062485[248] = 0.0;
   out_7484872184995062485[249] = 0.0;
   out_7484872184995062485[250] = 0.0;
   out_7484872184995062485[251] = 0.0;
   out_7484872184995062485[252] = 0.0;
   out_7484872184995062485[253] = 0.0;
   out_7484872184995062485[254] = 0.0;
   out_7484872184995062485[255] = 0.0;
   out_7484872184995062485[256] = 0.0;
   out_7484872184995062485[257] = 0.0;
   out_7484872184995062485[258] = 0.0;
   out_7484872184995062485[259] = 0.0;
   out_7484872184995062485[260] = 0.0;
   out_7484872184995062485[261] = 0.0;
   out_7484872184995062485[262] = 0.0;
   out_7484872184995062485[263] = 0.0;
   out_7484872184995062485[264] = 0.0;
   out_7484872184995062485[265] = 0.0;
   out_7484872184995062485[266] = 1.0;
   out_7484872184995062485[267] = 0.0;
   out_7484872184995062485[268] = 0.0;
   out_7484872184995062485[269] = 0.0;
   out_7484872184995062485[270] = 0.0;
   out_7484872184995062485[271] = 0.0;
   out_7484872184995062485[272] = 0.0;
   out_7484872184995062485[273] = 0.0;
   out_7484872184995062485[274] = 0.0;
   out_7484872184995062485[275] = 0.0;
   out_7484872184995062485[276] = 0.0;
   out_7484872184995062485[277] = 0.0;
   out_7484872184995062485[278] = 0.0;
   out_7484872184995062485[279] = 0.0;
   out_7484872184995062485[280] = 0.0;
   out_7484872184995062485[281] = 0.0;
   out_7484872184995062485[282] = 0.0;
   out_7484872184995062485[283] = 0.0;
   out_7484872184995062485[284] = 0.0;
   out_7484872184995062485[285] = 1.0;
   out_7484872184995062485[286] = 0.0;
   out_7484872184995062485[287] = 0.0;
   out_7484872184995062485[288] = 0.0;
   out_7484872184995062485[289] = 0.0;
   out_7484872184995062485[290] = 0.0;
   out_7484872184995062485[291] = 0.0;
   out_7484872184995062485[292] = 0.0;
   out_7484872184995062485[293] = 0.0;
   out_7484872184995062485[294] = 0.0;
   out_7484872184995062485[295] = 0.0;
   out_7484872184995062485[296] = 0.0;
   out_7484872184995062485[297] = 0.0;
   out_7484872184995062485[298] = 0.0;
   out_7484872184995062485[299] = 0.0;
   out_7484872184995062485[300] = 0.0;
   out_7484872184995062485[301] = 0.0;
   out_7484872184995062485[302] = 0.0;
   out_7484872184995062485[303] = 0.0;
   out_7484872184995062485[304] = 1.0;
   out_7484872184995062485[305] = 0.0;
   out_7484872184995062485[306] = 0.0;
   out_7484872184995062485[307] = 0.0;
   out_7484872184995062485[308] = 0.0;
   out_7484872184995062485[309] = 0.0;
   out_7484872184995062485[310] = 0.0;
   out_7484872184995062485[311] = 0.0;
   out_7484872184995062485[312] = 0.0;
   out_7484872184995062485[313] = 0.0;
   out_7484872184995062485[314] = 0.0;
   out_7484872184995062485[315] = 0.0;
   out_7484872184995062485[316] = 0.0;
   out_7484872184995062485[317] = 0.0;
   out_7484872184995062485[318] = 0.0;
   out_7484872184995062485[319] = 0.0;
   out_7484872184995062485[320] = 0.0;
   out_7484872184995062485[321] = 0.0;
   out_7484872184995062485[322] = 0.0;
   out_7484872184995062485[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3483512913210300020) {
   out_3483512913210300020[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3483512913210300020[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3483512913210300020[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3483512913210300020[3] = dt*state[12] + state[3];
   out_3483512913210300020[4] = dt*state[13] + state[4];
   out_3483512913210300020[5] = dt*state[14] + state[5];
   out_3483512913210300020[6] = state[6];
   out_3483512913210300020[7] = state[7];
   out_3483512913210300020[8] = state[8];
   out_3483512913210300020[9] = state[9];
   out_3483512913210300020[10] = state[10];
   out_3483512913210300020[11] = state[11];
   out_3483512913210300020[12] = state[12];
   out_3483512913210300020[13] = state[13];
   out_3483512913210300020[14] = state[14];
   out_3483512913210300020[15] = state[15];
   out_3483512913210300020[16] = state[16];
   out_3483512913210300020[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4727185147399752053) {
   out_4727185147399752053[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4727185147399752053[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4727185147399752053[2] = 0;
   out_4727185147399752053[3] = 0;
   out_4727185147399752053[4] = 0;
   out_4727185147399752053[5] = 0;
   out_4727185147399752053[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4727185147399752053[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4727185147399752053[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4727185147399752053[9] = 0;
   out_4727185147399752053[10] = 0;
   out_4727185147399752053[11] = 0;
   out_4727185147399752053[12] = 0;
   out_4727185147399752053[13] = 0;
   out_4727185147399752053[14] = 0;
   out_4727185147399752053[15] = 0;
   out_4727185147399752053[16] = 0;
   out_4727185147399752053[17] = 0;
   out_4727185147399752053[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4727185147399752053[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4727185147399752053[20] = 0;
   out_4727185147399752053[21] = 0;
   out_4727185147399752053[22] = 0;
   out_4727185147399752053[23] = 0;
   out_4727185147399752053[24] = 0;
   out_4727185147399752053[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4727185147399752053[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4727185147399752053[27] = 0;
   out_4727185147399752053[28] = 0;
   out_4727185147399752053[29] = 0;
   out_4727185147399752053[30] = 0;
   out_4727185147399752053[31] = 0;
   out_4727185147399752053[32] = 0;
   out_4727185147399752053[33] = 0;
   out_4727185147399752053[34] = 0;
   out_4727185147399752053[35] = 0;
   out_4727185147399752053[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4727185147399752053[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4727185147399752053[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4727185147399752053[39] = 0;
   out_4727185147399752053[40] = 0;
   out_4727185147399752053[41] = 0;
   out_4727185147399752053[42] = 0;
   out_4727185147399752053[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4727185147399752053[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4727185147399752053[45] = 0;
   out_4727185147399752053[46] = 0;
   out_4727185147399752053[47] = 0;
   out_4727185147399752053[48] = 0;
   out_4727185147399752053[49] = 0;
   out_4727185147399752053[50] = 0;
   out_4727185147399752053[51] = 0;
   out_4727185147399752053[52] = 0;
   out_4727185147399752053[53] = 0;
   out_4727185147399752053[54] = 0;
   out_4727185147399752053[55] = 0;
   out_4727185147399752053[56] = 0;
   out_4727185147399752053[57] = 1;
   out_4727185147399752053[58] = 0;
   out_4727185147399752053[59] = 0;
   out_4727185147399752053[60] = 0;
   out_4727185147399752053[61] = 0;
   out_4727185147399752053[62] = 0;
   out_4727185147399752053[63] = 0;
   out_4727185147399752053[64] = 0;
   out_4727185147399752053[65] = 0;
   out_4727185147399752053[66] = dt;
   out_4727185147399752053[67] = 0;
   out_4727185147399752053[68] = 0;
   out_4727185147399752053[69] = 0;
   out_4727185147399752053[70] = 0;
   out_4727185147399752053[71] = 0;
   out_4727185147399752053[72] = 0;
   out_4727185147399752053[73] = 0;
   out_4727185147399752053[74] = 0;
   out_4727185147399752053[75] = 0;
   out_4727185147399752053[76] = 1;
   out_4727185147399752053[77] = 0;
   out_4727185147399752053[78] = 0;
   out_4727185147399752053[79] = 0;
   out_4727185147399752053[80] = 0;
   out_4727185147399752053[81] = 0;
   out_4727185147399752053[82] = 0;
   out_4727185147399752053[83] = 0;
   out_4727185147399752053[84] = 0;
   out_4727185147399752053[85] = dt;
   out_4727185147399752053[86] = 0;
   out_4727185147399752053[87] = 0;
   out_4727185147399752053[88] = 0;
   out_4727185147399752053[89] = 0;
   out_4727185147399752053[90] = 0;
   out_4727185147399752053[91] = 0;
   out_4727185147399752053[92] = 0;
   out_4727185147399752053[93] = 0;
   out_4727185147399752053[94] = 0;
   out_4727185147399752053[95] = 1;
   out_4727185147399752053[96] = 0;
   out_4727185147399752053[97] = 0;
   out_4727185147399752053[98] = 0;
   out_4727185147399752053[99] = 0;
   out_4727185147399752053[100] = 0;
   out_4727185147399752053[101] = 0;
   out_4727185147399752053[102] = 0;
   out_4727185147399752053[103] = 0;
   out_4727185147399752053[104] = dt;
   out_4727185147399752053[105] = 0;
   out_4727185147399752053[106] = 0;
   out_4727185147399752053[107] = 0;
   out_4727185147399752053[108] = 0;
   out_4727185147399752053[109] = 0;
   out_4727185147399752053[110] = 0;
   out_4727185147399752053[111] = 0;
   out_4727185147399752053[112] = 0;
   out_4727185147399752053[113] = 0;
   out_4727185147399752053[114] = 1;
   out_4727185147399752053[115] = 0;
   out_4727185147399752053[116] = 0;
   out_4727185147399752053[117] = 0;
   out_4727185147399752053[118] = 0;
   out_4727185147399752053[119] = 0;
   out_4727185147399752053[120] = 0;
   out_4727185147399752053[121] = 0;
   out_4727185147399752053[122] = 0;
   out_4727185147399752053[123] = 0;
   out_4727185147399752053[124] = 0;
   out_4727185147399752053[125] = 0;
   out_4727185147399752053[126] = 0;
   out_4727185147399752053[127] = 0;
   out_4727185147399752053[128] = 0;
   out_4727185147399752053[129] = 0;
   out_4727185147399752053[130] = 0;
   out_4727185147399752053[131] = 0;
   out_4727185147399752053[132] = 0;
   out_4727185147399752053[133] = 1;
   out_4727185147399752053[134] = 0;
   out_4727185147399752053[135] = 0;
   out_4727185147399752053[136] = 0;
   out_4727185147399752053[137] = 0;
   out_4727185147399752053[138] = 0;
   out_4727185147399752053[139] = 0;
   out_4727185147399752053[140] = 0;
   out_4727185147399752053[141] = 0;
   out_4727185147399752053[142] = 0;
   out_4727185147399752053[143] = 0;
   out_4727185147399752053[144] = 0;
   out_4727185147399752053[145] = 0;
   out_4727185147399752053[146] = 0;
   out_4727185147399752053[147] = 0;
   out_4727185147399752053[148] = 0;
   out_4727185147399752053[149] = 0;
   out_4727185147399752053[150] = 0;
   out_4727185147399752053[151] = 0;
   out_4727185147399752053[152] = 1;
   out_4727185147399752053[153] = 0;
   out_4727185147399752053[154] = 0;
   out_4727185147399752053[155] = 0;
   out_4727185147399752053[156] = 0;
   out_4727185147399752053[157] = 0;
   out_4727185147399752053[158] = 0;
   out_4727185147399752053[159] = 0;
   out_4727185147399752053[160] = 0;
   out_4727185147399752053[161] = 0;
   out_4727185147399752053[162] = 0;
   out_4727185147399752053[163] = 0;
   out_4727185147399752053[164] = 0;
   out_4727185147399752053[165] = 0;
   out_4727185147399752053[166] = 0;
   out_4727185147399752053[167] = 0;
   out_4727185147399752053[168] = 0;
   out_4727185147399752053[169] = 0;
   out_4727185147399752053[170] = 0;
   out_4727185147399752053[171] = 1;
   out_4727185147399752053[172] = 0;
   out_4727185147399752053[173] = 0;
   out_4727185147399752053[174] = 0;
   out_4727185147399752053[175] = 0;
   out_4727185147399752053[176] = 0;
   out_4727185147399752053[177] = 0;
   out_4727185147399752053[178] = 0;
   out_4727185147399752053[179] = 0;
   out_4727185147399752053[180] = 0;
   out_4727185147399752053[181] = 0;
   out_4727185147399752053[182] = 0;
   out_4727185147399752053[183] = 0;
   out_4727185147399752053[184] = 0;
   out_4727185147399752053[185] = 0;
   out_4727185147399752053[186] = 0;
   out_4727185147399752053[187] = 0;
   out_4727185147399752053[188] = 0;
   out_4727185147399752053[189] = 0;
   out_4727185147399752053[190] = 1;
   out_4727185147399752053[191] = 0;
   out_4727185147399752053[192] = 0;
   out_4727185147399752053[193] = 0;
   out_4727185147399752053[194] = 0;
   out_4727185147399752053[195] = 0;
   out_4727185147399752053[196] = 0;
   out_4727185147399752053[197] = 0;
   out_4727185147399752053[198] = 0;
   out_4727185147399752053[199] = 0;
   out_4727185147399752053[200] = 0;
   out_4727185147399752053[201] = 0;
   out_4727185147399752053[202] = 0;
   out_4727185147399752053[203] = 0;
   out_4727185147399752053[204] = 0;
   out_4727185147399752053[205] = 0;
   out_4727185147399752053[206] = 0;
   out_4727185147399752053[207] = 0;
   out_4727185147399752053[208] = 0;
   out_4727185147399752053[209] = 1;
   out_4727185147399752053[210] = 0;
   out_4727185147399752053[211] = 0;
   out_4727185147399752053[212] = 0;
   out_4727185147399752053[213] = 0;
   out_4727185147399752053[214] = 0;
   out_4727185147399752053[215] = 0;
   out_4727185147399752053[216] = 0;
   out_4727185147399752053[217] = 0;
   out_4727185147399752053[218] = 0;
   out_4727185147399752053[219] = 0;
   out_4727185147399752053[220] = 0;
   out_4727185147399752053[221] = 0;
   out_4727185147399752053[222] = 0;
   out_4727185147399752053[223] = 0;
   out_4727185147399752053[224] = 0;
   out_4727185147399752053[225] = 0;
   out_4727185147399752053[226] = 0;
   out_4727185147399752053[227] = 0;
   out_4727185147399752053[228] = 1;
   out_4727185147399752053[229] = 0;
   out_4727185147399752053[230] = 0;
   out_4727185147399752053[231] = 0;
   out_4727185147399752053[232] = 0;
   out_4727185147399752053[233] = 0;
   out_4727185147399752053[234] = 0;
   out_4727185147399752053[235] = 0;
   out_4727185147399752053[236] = 0;
   out_4727185147399752053[237] = 0;
   out_4727185147399752053[238] = 0;
   out_4727185147399752053[239] = 0;
   out_4727185147399752053[240] = 0;
   out_4727185147399752053[241] = 0;
   out_4727185147399752053[242] = 0;
   out_4727185147399752053[243] = 0;
   out_4727185147399752053[244] = 0;
   out_4727185147399752053[245] = 0;
   out_4727185147399752053[246] = 0;
   out_4727185147399752053[247] = 1;
   out_4727185147399752053[248] = 0;
   out_4727185147399752053[249] = 0;
   out_4727185147399752053[250] = 0;
   out_4727185147399752053[251] = 0;
   out_4727185147399752053[252] = 0;
   out_4727185147399752053[253] = 0;
   out_4727185147399752053[254] = 0;
   out_4727185147399752053[255] = 0;
   out_4727185147399752053[256] = 0;
   out_4727185147399752053[257] = 0;
   out_4727185147399752053[258] = 0;
   out_4727185147399752053[259] = 0;
   out_4727185147399752053[260] = 0;
   out_4727185147399752053[261] = 0;
   out_4727185147399752053[262] = 0;
   out_4727185147399752053[263] = 0;
   out_4727185147399752053[264] = 0;
   out_4727185147399752053[265] = 0;
   out_4727185147399752053[266] = 1;
   out_4727185147399752053[267] = 0;
   out_4727185147399752053[268] = 0;
   out_4727185147399752053[269] = 0;
   out_4727185147399752053[270] = 0;
   out_4727185147399752053[271] = 0;
   out_4727185147399752053[272] = 0;
   out_4727185147399752053[273] = 0;
   out_4727185147399752053[274] = 0;
   out_4727185147399752053[275] = 0;
   out_4727185147399752053[276] = 0;
   out_4727185147399752053[277] = 0;
   out_4727185147399752053[278] = 0;
   out_4727185147399752053[279] = 0;
   out_4727185147399752053[280] = 0;
   out_4727185147399752053[281] = 0;
   out_4727185147399752053[282] = 0;
   out_4727185147399752053[283] = 0;
   out_4727185147399752053[284] = 0;
   out_4727185147399752053[285] = 1;
   out_4727185147399752053[286] = 0;
   out_4727185147399752053[287] = 0;
   out_4727185147399752053[288] = 0;
   out_4727185147399752053[289] = 0;
   out_4727185147399752053[290] = 0;
   out_4727185147399752053[291] = 0;
   out_4727185147399752053[292] = 0;
   out_4727185147399752053[293] = 0;
   out_4727185147399752053[294] = 0;
   out_4727185147399752053[295] = 0;
   out_4727185147399752053[296] = 0;
   out_4727185147399752053[297] = 0;
   out_4727185147399752053[298] = 0;
   out_4727185147399752053[299] = 0;
   out_4727185147399752053[300] = 0;
   out_4727185147399752053[301] = 0;
   out_4727185147399752053[302] = 0;
   out_4727185147399752053[303] = 0;
   out_4727185147399752053[304] = 1;
   out_4727185147399752053[305] = 0;
   out_4727185147399752053[306] = 0;
   out_4727185147399752053[307] = 0;
   out_4727185147399752053[308] = 0;
   out_4727185147399752053[309] = 0;
   out_4727185147399752053[310] = 0;
   out_4727185147399752053[311] = 0;
   out_4727185147399752053[312] = 0;
   out_4727185147399752053[313] = 0;
   out_4727185147399752053[314] = 0;
   out_4727185147399752053[315] = 0;
   out_4727185147399752053[316] = 0;
   out_4727185147399752053[317] = 0;
   out_4727185147399752053[318] = 0;
   out_4727185147399752053[319] = 0;
   out_4727185147399752053[320] = 0;
   out_4727185147399752053[321] = 0;
   out_4727185147399752053[322] = 0;
   out_4727185147399752053[323] = 1;
}
void h_4(double *state, double *unused, double *out_399298462388533185) {
   out_399298462388533185[0] = state[6] + state[9];
   out_399298462388533185[1] = state[7] + state[10];
   out_399298462388533185[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3713064975151154913) {
   out_3713064975151154913[0] = 0;
   out_3713064975151154913[1] = 0;
   out_3713064975151154913[2] = 0;
   out_3713064975151154913[3] = 0;
   out_3713064975151154913[4] = 0;
   out_3713064975151154913[5] = 0;
   out_3713064975151154913[6] = 1;
   out_3713064975151154913[7] = 0;
   out_3713064975151154913[8] = 0;
   out_3713064975151154913[9] = 1;
   out_3713064975151154913[10] = 0;
   out_3713064975151154913[11] = 0;
   out_3713064975151154913[12] = 0;
   out_3713064975151154913[13] = 0;
   out_3713064975151154913[14] = 0;
   out_3713064975151154913[15] = 0;
   out_3713064975151154913[16] = 0;
   out_3713064975151154913[17] = 0;
   out_3713064975151154913[18] = 0;
   out_3713064975151154913[19] = 0;
   out_3713064975151154913[20] = 0;
   out_3713064975151154913[21] = 0;
   out_3713064975151154913[22] = 0;
   out_3713064975151154913[23] = 0;
   out_3713064975151154913[24] = 0;
   out_3713064975151154913[25] = 1;
   out_3713064975151154913[26] = 0;
   out_3713064975151154913[27] = 0;
   out_3713064975151154913[28] = 1;
   out_3713064975151154913[29] = 0;
   out_3713064975151154913[30] = 0;
   out_3713064975151154913[31] = 0;
   out_3713064975151154913[32] = 0;
   out_3713064975151154913[33] = 0;
   out_3713064975151154913[34] = 0;
   out_3713064975151154913[35] = 0;
   out_3713064975151154913[36] = 0;
   out_3713064975151154913[37] = 0;
   out_3713064975151154913[38] = 0;
   out_3713064975151154913[39] = 0;
   out_3713064975151154913[40] = 0;
   out_3713064975151154913[41] = 0;
   out_3713064975151154913[42] = 0;
   out_3713064975151154913[43] = 0;
   out_3713064975151154913[44] = 1;
   out_3713064975151154913[45] = 0;
   out_3713064975151154913[46] = 0;
   out_3713064975151154913[47] = 1;
   out_3713064975151154913[48] = 0;
   out_3713064975151154913[49] = 0;
   out_3713064975151154913[50] = 0;
   out_3713064975151154913[51] = 0;
   out_3713064975151154913[52] = 0;
   out_3713064975151154913[53] = 0;
}
void h_10(double *state, double *unused, double *out_7689365428238261429) {
   out_7689365428238261429[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7689365428238261429[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7689365428238261429[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3316097641859222521) {
   out_3316097641859222521[0] = 0;
   out_3316097641859222521[1] = 9.8100000000000005*cos(state[1]);
   out_3316097641859222521[2] = 0;
   out_3316097641859222521[3] = 0;
   out_3316097641859222521[4] = -state[8];
   out_3316097641859222521[5] = state[7];
   out_3316097641859222521[6] = 0;
   out_3316097641859222521[7] = state[5];
   out_3316097641859222521[8] = -state[4];
   out_3316097641859222521[9] = 0;
   out_3316097641859222521[10] = 0;
   out_3316097641859222521[11] = 0;
   out_3316097641859222521[12] = 1;
   out_3316097641859222521[13] = 0;
   out_3316097641859222521[14] = 0;
   out_3316097641859222521[15] = 1;
   out_3316097641859222521[16] = 0;
   out_3316097641859222521[17] = 0;
   out_3316097641859222521[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3316097641859222521[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3316097641859222521[20] = 0;
   out_3316097641859222521[21] = state[8];
   out_3316097641859222521[22] = 0;
   out_3316097641859222521[23] = -state[6];
   out_3316097641859222521[24] = -state[5];
   out_3316097641859222521[25] = 0;
   out_3316097641859222521[26] = state[3];
   out_3316097641859222521[27] = 0;
   out_3316097641859222521[28] = 0;
   out_3316097641859222521[29] = 0;
   out_3316097641859222521[30] = 0;
   out_3316097641859222521[31] = 1;
   out_3316097641859222521[32] = 0;
   out_3316097641859222521[33] = 0;
   out_3316097641859222521[34] = 1;
   out_3316097641859222521[35] = 0;
   out_3316097641859222521[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3316097641859222521[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3316097641859222521[38] = 0;
   out_3316097641859222521[39] = -state[7];
   out_3316097641859222521[40] = state[6];
   out_3316097641859222521[41] = 0;
   out_3316097641859222521[42] = state[4];
   out_3316097641859222521[43] = -state[3];
   out_3316097641859222521[44] = 0;
   out_3316097641859222521[45] = 0;
   out_3316097641859222521[46] = 0;
   out_3316097641859222521[47] = 0;
   out_3316097641859222521[48] = 0;
   out_3316097641859222521[49] = 0;
   out_3316097641859222521[50] = 1;
   out_3316097641859222521[51] = 0;
   out_3316097641859222521[52] = 0;
   out_3316097641859222521[53] = 1;
}
void h_13(double *state, double *unused, double *out_7784108968209813223) {
   out_7784108968209813223[0] = state[3];
   out_7784108968209813223[1] = state[4];
   out_7784108968209813223[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3897566233165546016) {
   out_3897566233165546016[0] = 0;
   out_3897566233165546016[1] = 0;
   out_3897566233165546016[2] = 0;
   out_3897566233165546016[3] = 1;
   out_3897566233165546016[4] = 0;
   out_3897566233165546016[5] = 0;
   out_3897566233165546016[6] = 0;
   out_3897566233165546016[7] = 0;
   out_3897566233165546016[8] = 0;
   out_3897566233165546016[9] = 0;
   out_3897566233165546016[10] = 0;
   out_3897566233165546016[11] = 0;
   out_3897566233165546016[12] = 0;
   out_3897566233165546016[13] = 0;
   out_3897566233165546016[14] = 0;
   out_3897566233165546016[15] = 0;
   out_3897566233165546016[16] = 0;
   out_3897566233165546016[17] = 0;
   out_3897566233165546016[18] = 0;
   out_3897566233165546016[19] = 0;
   out_3897566233165546016[20] = 0;
   out_3897566233165546016[21] = 0;
   out_3897566233165546016[22] = 1;
   out_3897566233165546016[23] = 0;
   out_3897566233165546016[24] = 0;
   out_3897566233165546016[25] = 0;
   out_3897566233165546016[26] = 0;
   out_3897566233165546016[27] = 0;
   out_3897566233165546016[28] = 0;
   out_3897566233165546016[29] = 0;
   out_3897566233165546016[30] = 0;
   out_3897566233165546016[31] = 0;
   out_3897566233165546016[32] = 0;
   out_3897566233165546016[33] = 0;
   out_3897566233165546016[34] = 0;
   out_3897566233165546016[35] = 0;
   out_3897566233165546016[36] = 0;
   out_3897566233165546016[37] = 0;
   out_3897566233165546016[38] = 0;
   out_3897566233165546016[39] = 0;
   out_3897566233165546016[40] = 0;
   out_3897566233165546016[41] = 1;
   out_3897566233165546016[42] = 0;
   out_3897566233165546016[43] = 0;
   out_3897566233165546016[44] = 0;
   out_3897566233165546016[45] = 0;
   out_3897566233165546016[46] = 0;
   out_3897566233165546016[47] = 0;
   out_3897566233165546016[48] = 0;
   out_3897566233165546016[49] = 0;
   out_3897566233165546016[50] = 0;
   out_3897566233165546016[51] = 0;
   out_3897566233165546016[52] = 0;
   out_3897566233165546016[53] = 0;
}
void h_14(double *state, double *unused, double *out_435153870755525577) {
   out_435153870755525577[0] = state[6];
   out_435153870755525577[1] = state[7];
   out_435153870755525577[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6795853407446527209) {
   out_6795853407446527209[0] = 0;
   out_6795853407446527209[1] = 0;
   out_6795853407446527209[2] = 0;
   out_6795853407446527209[3] = 0;
   out_6795853407446527209[4] = 0;
   out_6795853407446527209[5] = 0;
   out_6795853407446527209[6] = 1;
   out_6795853407446527209[7] = 0;
   out_6795853407446527209[8] = 0;
   out_6795853407446527209[9] = 0;
   out_6795853407446527209[10] = 0;
   out_6795853407446527209[11] = 0;
   out_6795853407446527209[12] = 0;
   out_6795853407446527209[13] = 0;
   out_6795853407446527209[14] = 0;
   out_6795853407446527209[15] = 0;
   out_6795853407446527209[16] = 0;
   out_6795853407446527209[17] = 0;
   out_6795853407446527209[18] = 0;
   out_6795853407446527209[19] = 0;
   out_6795853407446527209[20] = 0;
   out_6795853407446527209[21] = 0;
   out_6795853407446527209[22] = 0;
   out_6795853407446527209[23] = 0;
   out_6795853407446527209[24] = 0;
   out_6795853407446527209[25] = 1;
   out_6795853407446527209[26] = 0;
   out_6795853407446527209[27] = 0;
   out_6795853407446527209[28] = 0;
   out_6795853407446527209[29] = 0;
   out_6795853407446527209[30] = 0;
   out_6795853407446527209[31] = 0;
   out_6795853407446527209[32] = 0;
   out_6795853407446527209[33] = 0;
   out_6795853407446527209[34] = 0;
   out_6795853407446527209[35] = 0;
   out_6795853407446527209[36] = 0;
   out_6795853407446527209[37] = 0;
   out_6795853407446527209[38] = 0;
   out_6795853407446527209[39] = 0;
   out_6795853407446527209[40] = 0;
   out_6795853407446527209[41] = 0;
   out_6795853407446527209[42] = 0;
   out_6795853407446527209[43] = 0;
   out_6795853407446527209[44] = 1;
   out_6795853407446527209[45] = 0;
   out_6795853407446527209[46] = 0;
   out_6795853407446527209[47] = 0;
   out_6795853407446527209[48] = 0;
   out_6795853407446527209[49] = 0;
   out_6795853407446527209[50] = 0;
   out_6795853407446527209[51] = 0;
   out_6795853407446527209[52] = 0;
   out_6795853407446527209[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8452390162825446619) {
  err_fun(nom_x, delta_x, out_8452390162825446619);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1485030758657907699) {
  inv_err_fun(nom_x, true_x, out_1485030758657907699);
}
void pose_H_mod_fun(double *state, double *out_7484872184995062485) {
  H_mod_fun(state, out_7484872184995062485);
}
void pose_f_fun(double *state, double dt, double *out_3483512913210300020) {
  f_fun(state,  dt, out_3483512913210300020);
}
void pose_F_fun(double *state, double dt, double *out_4727185147399752053) {
  F_fun(state,  dt, out_4727185147399752053);
}
void pose_h_4(double *state, double *unused, double *out_399298462388533185) {
  h_4(state, unused, out_399298462388533185);
}
void pose_H_4(double *state, double *unused, double *out_3713064975151154913) {
  H_4(state, unused, out_3713064975151154913);
}
void pose_h_10(double *state, double *unused, double *out_7689365428238261429) {
  h_10(state, unused, out_7689365428238261429);
}
void pose_H_10(double *state, double *unused, double *out_3316097641859222521) {
  H_10(state, unused, out_3316097641859222521);
}
void pose_h_13(double *state, double *unused, double *out_7784108968209813223) {
  h_13(state, unused, out_7784108968209813223);
}
void pose_H_13(double *state, double *unused, double *out_3897566233165546016) {
  H_13(state, unused, out_3897566233165546016);
}
void pose_h_14(double *state, double *unused, double *out_435153870755525577) {
  h_14(state, unused, out_435153870755525577);
}
void pose_H_14(double *state, double *unused, double *out_6795853407446527209) {
  H_14(state, unused, out_6795853407446527209);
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
