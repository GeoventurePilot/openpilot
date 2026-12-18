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
void err_fun(double *nom_x, double *delta_x, double *out_3195660494842332366) {
   out_3195660494842332366[0] = delta_x[0] + nom_x[0];
   out_3195660494842332366[1] = delta_x[1] + nom_x[1];
   out_3195660494842332366[2] = delta_x[2] + nom_x[2];
   out_3195660494842332366[3] = delta_x[3] + nom_x[3];
   out_3195660494842332366[4] = delta_x[4] + nom_x[4];
   out_3195660494842332366[5] = delta_x[5] + nom_x[5];
   out_3195660494842332366[6] = delta_x[6] + nom_x[6];
   out_3195660494842332366[7] = delta_x[7] + nom_x[7];
   out_3195660494842332366[8] = delta_x[8] + nom_x[8];
   out_3195660494842332366[9] = delta_x[9] + nom_x[9];
   out_3195660494842332366[10] = delta_x[10] + nom_x[10];
   out_3195660494842332366[11] = delta_x[11] + nom_x[11];
   out_3195660494842332366[12] = delta_x[12] + nom_x[12];
   out_3195660494842332366[13] = delta_x[13] + nom_x[13];
   out_3195660494842332366[14] = delta_x[14] + nom_x[14];
   out_3195660494842332366[15] = delta_x[15] + nom_x[15];
   out_3195660494842332366[16] = delta_x[16] + nom_x[16];
   out_3195660494842332366[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9117695800507574051) {
   out_9117695800507574051[0] = -nom_x[0] + true_x[0];
   out_9117695800507574051[1] = -nom_x[1] + true_x[1];
   out_9117695800507574051[2] = -nom_x[2] + true_x[2];
   out_9117695800507574051[3] = -nom_x[3] + true_x[3];
   out_9117695800507574051[4] = -nom_x[4] + true_x[4];
   out_9117695800507574051[5] = -nom_x[5] + true_x[5];
   out_9117695800507574051[6] = -nom_x[6] + true_x[6];
   out_9117695800507574051[7] = -nom_x[7] + true_x[7];
   out_9117695800507574051[8] = -nom_x[8] + true_x[8];
   out_9117695800507574051[9] = -nom_x[9] + true_x[9];
   out_9117695800507574051[10] = -nom_x[10] + true_x[10];
   out_9117695800507574051[11] = -nom_x[11] + true_x[11];
   out_9117695800507574051[12] = -nom_x[12] + true_x[12];
   out_9117695800507574051[13] = -nom_x[13] + true_x[13];
   out_9117695800507574051[14] = -nom_x[14] + true_x[14];
   out_9117695800507574051[15] = -nom_x[15] + true_x[15];
   out_9117695800507574051[16] = -nom_x[16] + true_x[16];
   out_9117695800507574051[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2512563961972213487) {
   out_2512563961972213487[0] = 1.0;
   out_2512563961972213487[1] = 0.0;
   out_2512563961972213487[2] = 0.0;
   out_2512563961972213487[3] = 0.0;
   out_2512563961972213487[4] = 0.0;
   out_2512563961972213487[5] = 0.0;
   out_2512563961972213487[6] = 0.0;
   out_2512563961972213487[7] = 0.0;
   out_2512563961972213487[8] = 0.0;
   out_2512563961972213487[9] = 0.0;
   out_2512563961972213487[10] = 0.0;
   out_2512563961972213487[11] = 0.0;
   out_2512563961972213487[12] = 0.0;
   out_2512563961972213487[13] = 0.0;
   out_2512563961972213487[14] = 0.0;
   out_2512563961972213487[15] = 0.0;
   out_2512563961972213487[16] = 0.0;
   out_2512563961972213487[17] = 0.0;
   out_2512563961972213487[18] = 0.0;
   out_2512563961972213487[19] = 1.0;
   out_2512563961972213487[20] = 0.0;
   out_2512563961972213487[21] = 0.0;
   out_2512563961972213487[22] = 0.0;
   out_2512563961972213487[23] = 0.0;
   out_2512563961972213487[24] = 0.0;
   out_2512563961972213487[25] = 0.0;
   out_2512563961972213487[26] = 0.0;
   out_2512563961972213487[27] = 0.0;
   out_2512563961972213487[28] = 0.0;
   out_2512563961972213487[29] = 0.0;
   out_2512563961972213487[30] = 0.0;
   out_2512563961972213487[31] = 0.0;
   out_2512563961972213487[32] = 0.0;
   out_2512563961972213487[33] = 0.0;
   out_2512563961972213487[34] = 0.0;
   out_2512563961972213487[35] = 0.0;
   out_2512563961972213487[36] = 0.0;
   out_2512563961972213487[37] = 0.0;
   out_2512563961972213487[38] = 1.0;
   out_2512563961972213487[39] = 0.0;
   out_2512563961972213487[40] = 0.0;
   out_2512563961972213487[41] = 0.0;
   out_2512563961972213487[42] = 0.0;
   out_2512563961972213487[43] = 0.0;
   out_2512563961972213487[44] = 0.0;
   out_2512563961972213487[45] = 0.0;
   out_2512563961972213487[46] = 0.0;
   out_2512563961972213487[47] = 0.0;
   out_2512563961972213487[48] = 0.0;
   out_2512563961972213487[49] = 0.0;
   out_2512563961972213487[50] = 0.0;
   out_2512563961972213487[51] = 0.0;
   out_2512563961972213487[52] = 0.0;
   out_2512563961972213487[53] = 0.0;
   out_2512563961972213487[54] = 0.0;
   out_2512563961972213487[55] = 0.0;
   out_2512563961972213487[56] = 0.0;
   out_2512563961972213487[57] = 1.0;
   out_2512563961972213487[58] = 0.0;
   out_2512563961972213487[59] = 0.0;
   out_2512563961972213487[60] = 0.0;
   out_2512563961972213487[61] = 0.0;
   out_2512563961972213487[62] = 0.0;
   out_2512563961972213487[63] = 0.0;
   out_2512563961972213487[64] = 0.0;
   out_2512563961972213487[65] = 0.0;
   out_2512563961972213487[66] = 0.0;
   out_2512563961972213487[67] = 0.0;
   out_2512563961972213487[68] = 0.0;
   out_2512563961972213487[69] = 0.0;
   out_2512563961972213487[70] = 0.0;
   out_2512563961972213487[71] = 0.0;
   out_2512563961972213487[72] = 0.0;
   out_2512563961972213487[73] = 0.0;
   out_2512563961972213487[74] = 0.0;
   out_2512563961972213487[75] = 0.0;
   out_2512563961972213487[76] = 1.0;
   out_2512563961972213487[77] = 0.0;
   out_2512563961972213487[78] = 0.0;
   out_2512563961972213487[79] = 0.0;
   out_2512563961972213487[80] = 0.0;
   out_2512563961972213487[81] = 0.0;
   out_2512563961972213487[82] = 0.0;
   out_2512563961972213487[83] = 0.0;
   out_2512563961972213487[84] = 0.0;
   out_2512563961972213487[85] = 0.0;
   out_2512563961972213487[86] = 0.0;
   out_2512563961972213487[87] = 0.0;
   out_2512563961972213487[88] = 0.0;
   out_2512563961972213487[89] = 0.0;
   out_2512563961972213487[90] = 0.0;
   out_2512563961972213487[91] = 0.0;
   out_2512563961972213487[92] = 0.0;
   out_2512563961972213487[93] = 0.0;
   out_2512563961972213487[94] = 0.0;
   out_2512563961972213487[95] = 1.0;
   out_2512563961972213487[96] = 0.0;
   out_2512563961972213487[97] = 0.0;
   out_2512563961972213487[98] = 0.0;
   out_2512563961972213487[99] = 0.0;
   out_2512563961972213487[100] = 0.0;
   out_2512563961972213487[101] = 0.0;
   out_2512563961972213487[102] = 0.0;
   out_2512563961972213487[103] = 0.0;
   out_2512563961972213487[104] = 0.0;
   out_2512563961972213487[105] = 0.0;
   out_2512563961972213487[106] = 0.0;
   out_2512563961972213487[107] = 0.0;
   out_2512563961972213487[108] = 0.0;
   out_2512563961972213487[109] = 0.0;
   out_2512563961972213487[110] = 0.0;
   out_2512563961972213487[111] = 0.0;
   out_2512563961972213487[112] = 0.0;
   out_2512563961972213487[113] = 0.0;
   out_2512563961972213487[114] = 1.0;
   out_2512563961972213487[115] = 0.0;
   out_2512563961972213487[116] = 0.0;
   out_2512563961972213487[117] = 0.0;
   out_2512563961972213487[118] = 0.0;
   out_2512563961972213487[119] = 0.0;
   out_2512563961972213487[120] = 0.0;
   out_2512563961972213487[121] = 0.0;
   out_2512563961972213487[122] = 0.0;
   out_2512563961972213487[123] = 0.0;
   out_2512563961972213487[124] = 0.0;
   out_2512563961972213487[125] = 0.0;
   out_2512563961972213487[126] = 0.0;
   out_2512563961972213487[127] = 0.0;
   out_2512563961972213487[128] = 0.0;
   out_2512563961972213487[129] = 0.0;
   out_2512563961972213487[130] = 0.0;
   out_2512563961972213487[131] = 0.0;
   out_2512563961972213487[132] = 0.0;
   out_2512563961972213487[133] = 1.0;
   out_2512563961972213487[134] = 0.0;
   out_2512563961972213487[135] = 0.0;
   out_2512563961972213487[136] = 0.0;
   out_2512563961972213487[137] = 0.0;
   out_2512563961972213487[138] = 0.0;
   out_2512563961972213487[139] = 0.0;
   out_2512563961972213487[140] = 0.0;
   out_2512563961972213487[141] = 0.0;
   out_2512563961972213487[142] = 0.0;
   out_2512563961972213487[143] = 0.0;
   out_2512563961972213487[144] = 0.0;
   out_2512563961972213487[145] = 0.0;
   out_2512563961972213487[146] = 0.0;
   out_2512563961972213487[147] = 0.0;
   out_2512563961972213487[148] = 0.0;
   out_2512563961972213487[149] = 0.0;
   out_2512563961972213487[150] = 0.0;
   out_2512563961972213487[151] = 0.0;
   out_2512563961972213487[152] = 1.0;
   out_2512563961972213487[153] = 0.0;
   out_2512563961972213487[154] = 0.0;
   out_2512563961972213487[155] = 0.0;
   out_2512563961972213487[156] = 0.0;
   out_2512563961972213487[157] = 0.0;
   out_2512563961972213487[158] = 0.0;
   out_2512563961972213487[159] = 0.0;
   out_2512563961972213487[160] = 0.0;
   out_2512563961972213487[161] = 0.0;
   out_2512563961972213487[162] = 0.0;
   out_2512563961972213487[163] = 0.0;
   out_2512563961972213487[164] = 0.0;
   out_2512563961972213487[165] = 0.0;
   out_2512563961972213487[166] = 0.0;
   out_2512563961972213487[167] = 0.0;
   out_2512563961972213487[168] = 0.0;
   out_2512563961972213487[169] = 0.0;
   out_2512563961972213487[170] = 0.0;
   out_2512563961972213487[171] = 1.0;
   out_2512563961972213487[172] = 0.0;
   out_2512563961972213487[173] = 0.0;
   out_2512563961972213487[174] = 0.0;
   out_2512563961972213487[175] = 0.0;
   out_2512563961972213487[176] = 0.0;
   out_2512563961972213487[177] = 0.0;
   out_2512563961972213487[178] = 0.0;
   out_2512563961972213487[179] = 0.0;
   out_2512563961972213487[180] = 0.0;
   out_2512563961972213487[181] = 0.0;
   out_2512563961972213487[182] = 0.0;
   out_2512563961972213487[183] = 0.0;
   out_2512563961972213487[184] = 0.0;
   out_2512563961972213487[185] = 0.0;
   out_2512563961972213487[186] = 0.0;
   out_2512563961972213487[187] = 0.0;
   out_2512563961972213487[188] = 0.0;
   out_2512563961972213487[189] = 0.0;
   out_2512563961972213487[190] = 1.0;
   out_2512563961972213487[191] = 0.0;
   out_2512563961972213487[192] = 0.0;
   out_2512563961972213487[193] = 0.0;
   out_2512563961972213487[194] = 0.0;
   out_2512563961972213487[195] = 0.0;
   out_2512563961972213487[196] = 0.0;
   out_2512563961972213487[197] = 0.0;
   out_2512563961972213487[198] = 0.0;
   out_2512563961972213487[199] = 0.0;
   out_2512563961972213487[200] = 0.0;
   out_2512563961972213487[201] = 0.0;
   out_2512563961972213487[202] = 0.0;
   out_2512563961972213487[203] = 0.0;
   out_2512563961972213487[204] = 0.0;
   out_2512563961972213487[205] = 0.0;
   out_2512563961972213487[206] = 0.0;
   out_2512563961972213487[207] = 0.0;
   out_2512563961972213487[208] = 0.0;
   out_2512563961972213487[209] = 1.0;
   out_2512563961972213487[210] = 0.0;
   out_2512563961972213487[211] = 0.0;
   out_2512563961972213487[212] = 0.0;
   out_2512563961972213487[213] = 0.0;
   out_2512563961972213487[214] = 0.0;
   out_2512563961972213487[215] = 0.0;
   out_2512563961972213487[216] = 0.0;
   out_2512563961972213487[217] = 0.0;
   out_2512563961972213487[218] = 0.0;
   out_2512563961972213487[219] = 0.0;
   out_2512563961972213487[220] = 0.0;
   out_2512563961972213487[221] = 0.0;
   out_2512563961972213487[222] = 0.0;
   out_2512563961972213487[223] = 0.0;
   out_2512563961972213487[224] = 0.0;
   out_2512563961972213487[225] = 0.0;
   out_2512563961972213487[226] = 0.0;
   out_2512563961972213487[227] = 0.0;
   out_2512563961972213487[228] = 1.0;
   out_2512563961972213487[229] = 0.0;
   out_2512563961972213487[230] = 0.0;
   out_2512563961972213487[231] = 0.0;
   out_2512563961972213487[232] = 0.0;
   out_2512563961972213487[233] = 0.0;
   out_2512563961972213487[234] = 0.0;
   out_2512563961972213487[235] = 0.0;
   out_2512563961972213487[236] = 0.0;
   out_2512563961972213487[237] = 0.0;
   out_2512563961972213487[238] = 0.0;
   out_2512563961972213487[239] = 0.0;
   out_2512563961972213487[240] = 0.0;
   out_2512563961972213487[241] = 0.0;
   out_2512563961972213487[242] = 0.0;
   out_2512563961972213487[243] = 0.0;
   out_2512563961972213487[244] = 0.0;
   out_2512563961972213487[245] = 0.0;
   out_2512563961972213487[246] = 0.0;
   out_2512563961972213487[247] = 1.0;
   out_2512563961972213487[248] = 0.0;
   out_2512563961972213487[249] = 0.0;
   out_2512563961972213487[250] = 0.0;
   out_2512563961972213487[251] = 0.0;
   out_2512563961972213487[252] = 0.0;
   out_2512563961972213487[253] = 0.0;
   out_2512563961972213487[254] = 0.0;
   out_2512563961972213487[255] = 0.0;
   out_2512563961972213487[256] = 0.0;
   out_2512563961972213487[257] = 0.0;
   out_2512563961972213487[258] = 0.0;
   out_2512563961972213487[259] = 0.0;
   out_2512563961972213487[260] = 0.0;
   out_2512563961972213487[261] = 0.0;
   out_2512563961972213487[262] = 0.0;
   out_2512563961972213487[263] = 0.0;
   out_2512563961972213487[264] = 0.0;
   out_2512563961972213487[265] = 0.0;
   out_2512563961972213487[266] = 1.0;
   out_2512563961972213487[267] = 0.0;
   out_2512563961972213487[268] = 0.0;
   out_2512563961972213487[269] = 0.0;
   out_2512563961972213487[270] = 0.0;
   out_2512563961972213487[271] = 0.0;
   out_2512563961972213487[272] = 0.0;
   out_2512563961972213487[273] = 0.0;
   out_2512563961972213487[274] = 0.0;
   out_2512563961972213487[275] = 0.0;
   out_2512563961972213487[276] = 0.0;
   out_2512563961972213487[277] = 0.0;
   out_2512563961972213487[278] = 0.0;
   out_2512563961972213487[279] = 0.0;
   out_2512563961972213487[280] = 0.0;
   out_2512563961972213487[281] = 0.0;
   out_2512563961972213487[282] = 0.0;
   out_2512563961972213487[283] = 0.0;
   out_2512563961972213487[284] = 0.0;
   out_2512563961972213487[285] = 1.0;
   out_2512563961972213487[286] = 0.0;
   out_2512563961972213487[287] = 0.0;
   out_2512563961972213487[288] = 0.0;
   out_2512563961972213487[289] = 0.0;
   out_2512563961972213487[290] = 0.0;
   out_2512563961972213487[291] = 0.0;
   out_2512563961972213487[292] = 0.0;
   out_2512563961972213487[293] = 0.0;
   out_2512563961972213487[294] = 0.0;
   out_2512563961972213487[295] = 0.0;
   out_2512563961972213487[296] = 0.0;
   out_2512563961972213487[297] = 0.0;
   out_2512563961972213487[298] = 0.0;
   out_2512563961972213487[299] = 0.0;
   out_2512563961972213487[300] = 0.0;
   out_2512563961972213487[301] = 0.0;
   out_2512563961972213487[302] = 0.0;
   out_2512563961972213487[303] = 0.0;
   out_2512563961972213487[304] = 1.0;
   out_2512563961972213487[305] = 0.0;
   out_2512563961972213487[306] = 0.0;
   out_2512563961972213487[307] = 0.0;
   out_2512563961972213487[308] = 0.0;
   out_2512563961972213487[309] = 0.0;
   out_2512563961972213487[310] = 0.0;
   out_2512563961972213487[311] = 0.0;
   out_2512563961972213487[312] = 0.0;
   out_2512563961972213487[313] = 0.0;
   out_2512563961972213487[314] = 0.0;
   out_2512563961972213487[315] = 0.0;
   out_2512563961972213487[316] = 0.0;
   out_2512563961972213487[317] = 0.0;
   out_2512563961972213487[318] = 0.0;
   out_2512563961972213487[319] = 0.0;
   out_2512563961972213487[320] = 0.0;
   out_2512563961972213487[321] = 0.0;
   out_2512563961972213487[322] = 0.0;
   out_2512563961972213487[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3966683792834956548) {
   out_3966683792834956548[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3966683792834956548[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3966683792834956548[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3966683792834956548[3] = dt*state[12] + state[3];
   out_3966683792834956548[4] = dt*state[13] + state[4];
   out_3966683792834956548[5] = dt*state[14] + state[5];
   out_3966683792834956548[6] = state[6];
   out_3966683792834956548[7] = state[7];
   out_3966683792834956548[8] = state[8];
   out_3966683792834956548[9] = state[9];
   out_3966683792834956548[10] = state[10];
   out_3966683792834956548[11] = state[11];
   out_3966683792834956548[12] = state[12];
   out_3966683792834956548[13] = state[13];
   out_3966683792834956548[14] = state[14];
   out_3966683792834956548[15] = state[15];
   out_3966683792834956548[16] = state[16];
   out_3966683792834956548[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7240044888999870295) {
   out_7240044888999870295[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7240044888999870295[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7240044888999870295[2] = 0;
   out_7240044888999870295[3] = 0;
   out_7240044888999870295[4] = 0;
   out_7240044888999870295[5] = 0;
   out_7240044888999870295[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7240044888999870295[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7240044888999870295[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7240044888999870295[9] = 0;
   out_7240044888999870295[10] = 0;
   out_7240044888999870295[11] = 0;
   out_7240044888999870295[12] = 0;
   out_7240044888999870295[13] = 0;
   out_7240044888999870295[14] = 0;
   out_7240044888999870295[15] = 0;
   out_7240044888999870295[16] = 0;
   out_7240044888999870295[17] = 0;
   out_7240044888999870295[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7240044888999870295[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7240044888999870295[20] = 0;
   out_7240044888999870295[21] = 0;
   out_7240044888999870295[22] = 0;
   out_7240044888999870295[23] = 0;
   out_7240044888999870295[24] = 0;
   out_7240044888999870295[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7240044888999870295[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7240044888999870295[27] = 0;
   out_7240044888999870295[28] = 0;
   out_7240044888999870295[29] = 0;
   out_7240044888999870295[30] = 0;
   out_7240044888999870295[31] = 0;
   out_7240044888999870295[32] = 0;
   out_7240044888999870295[33] = 0;
   out_7240044888999870295[34] = 0;
   out_7240044888999870295[35] = 0;
   out_7240044888999870295[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7240044888999870295[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7240044888999870295[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7240044888999870295[39] = 0;
   out_7240044888999870295[40] = 0;
   out_7240044888999870295[41] = 0;
   out_7240044888999870295[42] = 0;
   out_7240044888999870295[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7240044888999870295[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7240044888999870295[45] = 0;
   out_7240044888999870295[46] = 0;
   out_7240044888999870295[47] = 0;
   out_7240044888999870295[48] = 0;
   out_7240044888999870295[49] = 0;
   out_7240044888999870295[50] = 0;
   out_7240044888999870295[51] = 0;
   out_7240044888999870295[52] = 0;
   out_7240044888999870295[53] = 0;
   out_7240044888999870295[54] = 0;
   out_7240044888999870295[55] = 0;
   out_7240044888999870295[56] = 0;
   out_7240044888999870295[57] = 1;
   out_7240044888999870295[58] = 0;
   out_7240044888999870295[59] = 0;
   out_7240044888999870295[60] = 0;
   out_7240044888999870295[61] = 0;
   out_7240044888999870295[62] = 0;
   out_7240044888999870295[63] = 0;
   out_7240044888999870295[64] = 0;
   out_7240044888999870295[65] = 0;
   out_7240044888999870295[66] = dt;
   out_7240044888999870295[67] = 0;
   out_7240044888999870295[68] = 0;
   out_7240044888999870295[69] = 0;
   out_7240044888999870295[70] = 0;
   out_7240044888999870295[71] = 0;
   out_7240044888999870295[72] = 0;
   out_7240044888999870295[73] = 0;
   out_7240044888999870295[74] = 0;
   out_7240044888999870295[75] = 0;
   out_7240044888999870295[76] = 1;
   out_7240044888999870295[77] = 0;
   out_7240044888999870295[78] = 0;
   out_7240044888999870295[79] = 0;
   out_7240044888999870295[80] = 0;
   out_7240044888999870295[81] = 0;
   out_7240044888999870295[82] = 0;
   out_7240044888999870295[83] = 0;
   out_7240044888999870295[84] = 0;
   out_7240044888999870295[85] = dt;
   out_7240044888999870295[86] = 0;
   out_7240044888999870295[87] = 0;
   out_7240044888999870295[88] = 0;
   out_7240044888999870295[89] = 0;
   out_7240044888999870295[90] = 0;
   out_7240044888999870295[91] = 0;
   out_7240044888999870295[92] = 0;
   out_7240044888999870295[93] = 0;
   out_7240044888999870295[94] = 0;
   out_7240044888999870295[95] = 1;
   out_7240044888999870295[96] = 0;
   out_7240044888999870295[97] = 0;
   out_7240044888999870295[98] = 0;
   out_7240044888999870295[99] = 0;
   out_7240044888999870295[100] = 0;
   out_7240044888999870295[101] = 0;
   out_7240044888999870295[102] = 0;
   out_7240044888999870295[103] = 0;
   out_7240044888999870295[104] = dt;
   out_7240044888999870295[105] = 0;
   out_7240044888999870295[106] = 0;
   out_7240044888999870295[107] = 0;
   out_7240044888999870295[108] = 0;
   out_7240044888999870295[109] = 0;
   out_7240044888999870295[110] = 0;
   out_7240044888999870295[111] = 0;
   out_7240044888999870295[112] = 0;
   out_7240044888999870295[113] = 0;
   out_7240044888999870295[114] = 1;
   out_7240044888999870295[115] = 0;
   out_7240044888999870295[116] = 0;
   out_7240044888999870295[117] = 0;
   out_7240044888999870295[118] = 0;
   out_7240044888999870295[119] = 0;
   out_7240044888999870295[120] = 0;
   out_7240044888999870295[121] = 0;
   out_7240044888999870295[122] = 0;
   out_7240044888999870295[123] = 0;
   out_7240044888999870295[124] = 0;
   out_7240044888999870295[125] = 0;
   out_7240044888999870295[126] = 0;
   out_7240044888999870295[127] = 0;
   out_7240044888999870295[128] = 0;
   out_7240044888999870295[129] = 0;
   out_7240044888999870295[130] = 0;
   out_7240044888999870295[131] = 0;
   out_7240044888999870295[132] = 0;
   out_7240044888999870295[133] = 1;
   out_7240044888999870295[134] = 0;
   out_7240044888999870295[135] = 0;
   out_7240044888999870295[136] = 0;
   out_7240044888999870295[137] = 0;
   out_7240044888999870295[138] = 0;
   out_7240044888999870295[139] = 0;
   out_7240044888999870295[140] = 0;
   out_7240044888999870295[141] = 0;
   out_7240044888999870295[142] = 0;
   out_7240044888999870295[143] = 0;
   out_7240044888999870295[144] = 0;
   out_7240044888999870295[145] = 0;
   out_7240044888999870295[146] = 0;
   out_7240044888999870295[147] = 0;
   out_7240044888999870295[148] = 0;
   out_7240044888999870295[149] = 0;
   out_7240044888999870295[150] = 0;
   out_7240044888999870295[151] = 0;
   out_7240044888999870295[152] = 1;
   out_7240044888999870295[153] = 0;
   out_7240044888999870295[154] = 0;
   out_7240044888999870295[155] = 0;
   out_7240044888999870295[156] = 0;
   out_7240044888999870295[157] = 0;
   out_7240044888999870295[158] = 0;
   out_7240044888999870295[159] = 0;
   out_7240044888999870295[160] = 0;
   out_7240044888999870295[161] = 0;
   out_7240044888999870295[162] = 0;
   out_7240044888999870295[163] = 0;
   out_7240044888999870295[164] = 0;
   out_7240044888999870295[165] = 0;
   out_7240044888999870295[166] = 0;
   out_7240044888999870295[167] = 0;
   out_7240044888999870295[168] = 0;
   out_7240044888999870295[169] = 0;
   out_7240044888999870295[170] = 0;
   out_7240044888999870295[171] = 1;
   out_7240044888999870295[172] = 0;
   out_7240044888999870295[173] = 0;
   out_7240044888999870295[174] = 0;
   out_7240044888999870295[175] = 0;
   out_7240044888999870295[176] = 0;
   out_7240044888999870295[177] = 0;
   out_7240044888999870295[178] = 0;
   out_7240044888999870295[179] = 0;
   out_7240044888999870295[180] = 0;
   out_7240044888999870295[181] = 0;
   out_7240044888999870295[182] = 0;
   out_7240044888999870295[183] = 0;
   out_7240044888999870295[184] = 0;
   out_7240044888999870295[185] = 0;
   out_7240044888999870295[186] = 0;
   out_7240044888999870295[187] = 0;
   out_7240044888999870295[188] = 0;
   out_7240044888999870295[189] = 0;
   out_7240044888999870295[190] = 1;
   out_7240044888999870295[191] = 0;
   out_7240044888999870295[192] = 0;
   out_7240044888999870295[193] = 0;
   out_7240044888999870295[194] = 0;
   out_7240044888999870295[195] = 0;
   out_7240044888999870295[196] = 0;
   out_7240044888999870295[197] = 0;
   out_7240044888999870295[198] = 0;
   out_7240044888999870295[199] = 0;
   out_7240044888999870295[200] = 0;
   out_7240044888999870295[201] = 0;
   out_7240044888999870295[202] = 0;
   out_7240044888999870295[203] = 0;
   out_7240044888999870295[204] = 0;
   out_7240044888999870295[205] = 0;
   out_7240044888999870295[206] = 0;
   out_7240044888999870295[207] = 0;
   out_7240044888999870295[208] = 0;
   out_7240044888999870295[209] = 1;
   out_7240044888999870295[210] = 0;
   out_7240044888999870295[211] = 0;
   out_7240044888999870295[212] = 0;
   out_7240044888999870295[213] = 0;
   out_7240044888999870295[214] = 0;
   out_7240044888999870295[215] = 0;
   out_7240044888999870295[216] = 0;
   out_7240044888999870295[217] = 0;
   out_7240044888999870295[218] = 0;
   out_7240044888999870295[219] = 0;
   out_7240044888999870295[220] = 0;
   out_7240044888999870295[221] = 0;
   out_7240044888999870295[222] = 0;
   out_7240044888999870295[223] = 0;
   out_7240044888999870295[224] = 0;
   out_7240044888999870295[225] = 0;
   out_7240044888999870295[226] = 0;
   out_7240044888999870295[227] = 0;
   out_7240044888999870295[228] = 1;
   out_7240044888999870295[229] = 0;
   out_7240044888999870295[230] = 0;
   out_7240044888999870295[231] = 0;
   out_7240044888999870295[232] = 0;
   out_7240044888999870295[233] = 0;
   out_7240044888999870295[234] = 0;
   out_7240044888999870295[235] = 0;
   out_7240044888999870295[236] = 0;
   out_7240044888999870295[237] = 0;
   out_7240044888999870295[238] = 0;
   out_7240044888999870295[239] = 0;
   out_7240044888999870295[240] = 0;
   out_7240044888999870295[241] = 0;
   out_7240044888999870295[242] = 0;
   out_7240044888999870295[243] = 0;
   out_7240044888999870295[244] = 0;
   out_7240044888999870295[245] = 0;
   out_7240044888999870295[246] = 0;
   out_7240044888999870295[247] = 1;
   out_7240044888999870295[248] = 0;
   out_7240044888999870295[249] = 0;
   out_7240044888999870295[250] = 0;
   out_7240044888999870295[251] = 0;
   out_7240044888999870295[252] = 0;
   out_7240044888999870295[253] = 0;
   out_7240044888999870295[254] = 0;
   out_7240044888999870295[255] = 0;
   out_7240044888999870295[256] = 0;
   out_7240044888999870295[257] = 0;
   out_7240044888999870295[258] = 0;
   out_7240044888999870295[259] = 0;
   out_7240044888999870295[260] = 0;
   out_7240044888999870295[261] = 0;
   out_7240044888999870295[262] = 0;
   out_7240044888999870295[263] = 0;
   out_7240044888999870295[264] = 0;
   out_7240044888999870295[265] = 0;
   out_7240044888999870295[266] = 1;
   out_7240044888999870295[267] = 0;
   out_7240044888999870295[268] = 0;
   out_7240044888999870295[269] = 0;
   out_7240044888999870295[270] = 0;
   out_7240044888999870295[271] = 0;
   out_7240044888999870295[272] = 0;
   out_7240044888999870295[273] = 0;
   out_7240044888999870295[274] = 0;
   out_7240044888999870295[275] = 0;
   out_7240044888999870295[276] = 0;
   out_7240044888999870295[277] = 0;
   out_7240044888999870295[278] = 0;
   out_7240044888999870295[279] = 0;
   out_7240044888999870295[280] = 0;
   out_7240044888999870295[281] = 0;
   out_7240044888999870295[282] = 0;
   out_7240044888999870295[283] = 0;
   out_7240044888999870295[284] = 0;
   out_7240044888999870295[285] = 1;
   out_7240044888999870295[286] = 0;
   out_7240044888999870295[287] = 0;
   out_7240044888999870295[288] = 0;
   out_7240044888999870295[289] = 0;
   out_7240044888999870295[290] = 0;
   out_7240044888999870295[291] = 0;
   out_7240044888999870295[292] = 0;
   out_7240044888999870295[293] = 0;
   out_7240044888999870295[294] = 0;
   out_7240044888999870295[295] = 0;
   out_7240044888999870295[296] = 0;
   out_7240044888999870295[297] = 0;
   out_7240044888999870295[298] = 0;
   out_7240044888999870295[299] = 0;
   out_7240044888999870295[300] = 0;
   out_7240044888999870295[301] = 0;
   out_7240044888999870295[302] = 0;
   out_7240044888999870295[303] = 0;
   out_7240044888999870295[304] = 1;
   out_7240044888999870295[305] = 0;
   out_7240044888999870295[306] = 0;
   out_7240044888999870295[307] = 0;
   out_7240044888999870295[308] = 0;
   out_7240044888999870295[309] = 0;
   out_7240044888999870295[310] = 0;
   out_7240044888999870295[311] = 0;
   out_7240044888999870295[312] = 0;
   out_7240044888999870295[313] = 0;
   out_7240044888999870295[314] = 0;
   out_7240044888999870295[315] = 0;
   out_7240044888999870295[316] = 0;
   out_7240044888999870295[317] = 0;
   out_7240044888999870295[318] = 0;
   out_7240044888999870295[319] = 0;
   out_7240044888999870295[320] = 0;
   out_7240044888999870295[321] = 0;
   out_7240044888999870295[322] = 0;
   out_7240044888999870295[323] = 1;
}
void h_4(double *state, double *unused, double *out_4545440222656485349) {
   out_4545440222656485349[0] = state[6] + state[9];
   out_4545440222656485349[1] = state[7] + state[10];
   out_4545440222656485349[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2591461062695148659) {
   out_2591461062695148659[0] = 0;
   out_2591461062695148659[1] = 0;
   out_2591461062695148659[2] = 0;
   out_2591461062695148659[3] = 0;
   out_2591461062695148659[4] = 0;
   out_2591461062695148659[5] = 0;
   out_2591461062695148659[6] = 1;
   out_2591461062695148659[7] = 0;
   out_2591461062695148659[8] = 0;
   out_2591461062695148659[9] = 1;
   out_2591461062695148659[10] = 0;
   out_2591461062695148659[11] = 0;
   out_2591461062695148659[12] = 0;
   out_2591461062695148659[13] = 0;
   out_2591461062695148659[14] = 0;
   out_2591461062695148659[15] = 0;
   out_2591461062695148659[16] = 0;
   out_2591461062695148659[17] = 0;
   out_2591461062695148659[18] = 0;
   out_2591461062695148659[19] = 0;
   out_2591461062695148659[20] = 0;
   out_2591461062695148659[21] = 0;
   out_2591461062695148659[22] = 0;
   out_2591461062695148659[23] = 0;
   out_2591461062695148659[24] = 0;
   out_2591461062695148659[25] = 1;
   out_2591461062695148659[26] = 0;
   out_2591461062695148659[27] = 0;
   out_2591461062695148659[28] = 1;
   out_2591461062695148659[29] = 0;
   out_2591461062695148659[30] = 0;
   out_2591461062695148659[31] = 0;
   out_2591461062695148659[32] = 0;
   out_2591461062695148659[33] = 0;
   out_2591461062695148659[34] = 0;
   out_2591461062695148659[35] = 0;
   out_2591461062695148659[36] = 0;
   out_2591461062695148659[37] = 0;
   out_2591461062695148659[38] = 0;
   out_2591461062695148659[39] = 0;
   out_2591461062695148659[40] = 0;
   out_2591461062695148659[41] = 0;
   out_2591461062695148659[42] = 0;
   out_2591461062695148659[43] = 0;
   out_2591461062695148659[44] = 1;
   out_2591461062695148659[45] = 0;
   out_2591461062695148659[46] = 0;
   out_2591461062695148659[47] = 1;
   out_2591461062695148659[48] = 0;
   out_2591461062695148659[49] = 0;
   out_2591461062695148659[50] = 0;
   out_2591461062695148659[51] = 0;
   out_2591461062695148659[52] = 0;
   out_2591461062695148659[53] = 0;
}
void h_10(double *state, double *unused, double *out_8787728479650501391) {
   out_8787728479650501391[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8787728479650501391[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8787728479650501391[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4729769667914844963) {
   out_4729769667914844963[0] = 0;
   out_4729769667914844963[1] = 9.8100000000000005*cos(state[1]);
   out_4729769667914844963[2] = 0;
   out_4729769667914844963[3] = 0;
   out_4729769667914844963[4] = -state[8];
   out_4729769667914844963[5] = state[7];
   out_4729769667914844963[6] = 0;
   out_4729769667914844963[7] = state[5];
   out_4729769667914844963[8] = -state[4];
   out_4729769667914844963[9] = 0;
   out_4729769667914844963[10] = 0;
   out_4729769667914844963[11] = 0;
   out_4729769667914844963[12] = 1;
   out_4729769667914844963[13] = 0;
   out_4729769667914844963[14] = 0;
   out_4729769667914844963[15] = 1;
   out_4729769667914844963[16] = 0;
   out_4729769667914844963[17] = 0;
   out_4729769667914844963[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4729769667914844963[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4729769667914844963[20] = 0;
   out_4729769667914844963[21] = state[8];
   out_4729769667914844963[22] = 0;
   out_4729769667914844963[23] = -state[6];
   out_4729769667914844963[24] = -state[5];
   out_4729769667914844963[25] = 0;
   out_4729769667914844963[26] = state[3];
   out_4729769667914844963[27] = 0;
   out_4729769667914844963[28] = 0;
   out_4729769667914844963[29] = 0;
   out_4729769667914844963[30] = 0;
   out_4729769667914844963[31] = 1;
   out_4729769667914844963[32] = 0;
   out_4729769667914844963[33] = 0;
   out_4729769667914844963[34] = 1;
   out_4729769667914844963[35] = 0;
   out_4729769667914844963[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4729769667914844963[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4729769667914844963[38] = 0;
   out_4729769667914844963[39] = -state[7];
   out_4729769667914844963[40] = state[6];
   out_4729769667914844963[41] = 0;
   out_4729769667914844963[42] = state[4];
   out_4729769667914844963[43] = -state[3];
   out_4729769667914844963[44] = 0;
   out_4729769667914844963[45] = 0;
   out_4729769667914844963[46] = 0;
   out_4729769667914844963[47] = 0;
   out_4729769667914844963[48] = 0;
   out_4729769667914844963[49] = 0;
   out_4729769667914844963[50] = 1;
   out_4729769667914844963[51] = 0;
   out_4729769667914844963[52] = 0;
   out_4729769667914844963[53] = 1;
}
void h_13(double *state, double *unused, double *out_8519901571480423166) {
   out_8519901571480423166[0] = state[3];
   out_8519901571480423166[1] = state[4];
   out_8519901571480423166[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8244651802697702028) {
   out_8244651802697702028[0] = 0;
   out_8244651802697702028[1] = 0;
   out_8244651802697702028[2] = 0;
   out_8244651802697702028[3] = 1;
   out_8244651802697702028[4] = 0;
   out_8244651802697702028[5] = 0;
   out_8244651802697702028[6] = 0;
   out_8244651802697702028[7] = 0;
   out_8244651802697702028[8] = 0;
   out_8244651802697702028[9] = 0;
   out_8244651802697702028[10] = 0;
   out_8244651802697702028[11] = 0;
   out_8244651802697702028[12] = 0;
   out_8244651802697702028[13] = 0;
   out_8244651802697702028[14] = 0;
   out_8244651802697702028[15] = 0;
   out_8244651802697702028[16] = 0;
   out_8244651802697702028[17] = 0;
   out_8244651802697702028[18] = 0;
   out_8244651802697702028[19] = 0;
   out_8244651802697702028[20] = 0;
   out_8244651802697702028[21] = 0;
   out_8244651802697702028[22] = 1;
   out_8244651802697702028[23] = 0;
   out_8244651802697702028[24] = 0;
   out_8244651802697702028[25] = 0;
   out_8244651802697702028[26] = 0;
   out_8244651802697702028[27] = 0;
   out_8244651802697702028[28] = 0;
   out_8244651802697702028[29] = 0;
   out_8244651802697702028[30] = 0;
   out_8244651802697702028[31] = 0;
   out_8244651802697702028[32] = 0;
   out_8244651802697702028[33] = 0;
   out_8244651802697702028[34] = 0;
   out_8244651802697702028[35] = 0;
   out_8244651802697702028[36] = 0;
   out_8244651802697702028[37] = 0;
   out_8244651802697702028[38] = 0;
   out_8244651802697702028[39] = 0;
   out_8244651802697702028[40] = 0;
   out_8244651802697702028[41] = 1;
   out_8244651802697702028[42] = 0;
   out_8244651802697702028[43] = 0;
   out_8244651802697702028[44] = 0;
   out_8244651802697702028[45] = 0;
   out_8244651802697702028[46] = 0;
   out_8244651802697702028[47] = 0;
   out_8244651802697702028[48] = 0;
   out_8244651802697702028[49] = 0;
   out_8244651802697702028[50] = 0;
   out_8244651802697702028[51] = 0;
   out_8244651802697702028[52] = 0;
   out_8244651802697702028[53] = 0;
}
void h_14(double *state, double *unused, double *out_6148380739996014114) {
   out_6148380739996014114[0] = state[6];
   out_6148380739996014114[1] = state[7];
   out_6148380739996014114[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6554701919034633188) {
   out_6554701919034633188[0] = 0;
   out_6554701919034633188[1] = 0;
   out_6554701919034633188[2] = 0;
   out_6554701919034633188[3] = 0;
   out_6554701919034633188[4] = 0;
   out_6554701919034633188[5] = 0;
   out_6554701919034633188[6] = 1;
   out_6554701919034633188[7] = 0;
   out_6554701919034633188[8] = 0;
   out_6554701919034633188[9] = 0;
   out_6554701919034633188[10] = 0;
   out_6554701919034633188[11] = 0;
   out_6554701919034633188[12] = 0;
   out_6554701919034633188[13] = 0;
   out_6554701919034633188[14] = 0;
   out_6554701919034633188[15] = 0;
   out_6554701919034633188[16] = 0;
   out_6554701919034633188[17] = 0;
   out_6554701919034633188[18] = 0;
   out_6554701919034633188[19] = 0;
   out_6554701919034633188[20] = 0;
   out_6554701919034633188[21] = 0;
   out_6554701919034633188[22] = 0;
   out_6554701919034633188[23] = 0;
   out_6554701919034633188[24] = 0;
   out_6554701919034633188[25] = 1;
   out_6554701919034633188[26] = 0;
   out_6554701919034633188[27] = 0;
   out_6554701919034633188[28] = 0;
   out_6554701919034633188[29] = 0;
   out_6554701919034633188[30] = 0;
   out_6554701919034633188[31] = 0;
   out_6554701919034633188[32] = 0;
   out_6554701919034633188[33] = 0;
   out_6554701919034633188[34] = 0;
   out_6554701919034633188[35] = 0;
   out_6554701919034633188[36] = 0;
   out_6554701919034633188[37] = 0;
   out_6554701919034633188[38] = 0;
   out_6554701919034633188[39] = 0;
   out_6554701919034633188[40] = 0;
   out_6554701919034633188[41] = 0;
   out_6554701919034633188[42] = 0;
   out_6554701919034633188[43] = 0;
   out_6554701919034633188[44] = 1;
   out_6554701919034633188[45] = 0;
   out_6554701919034633188[46] = 0;
   out_6554701919034633188[47] = 0;
   out_6554701919034633188[48] = 0;
   out_6554701919034633188[49] = 0;
   out_6554701919034633188[50] = 0;
   out_6554701919034633188[51] = 0;
   out_6554701919034633188[52] = 0;
   out_6554701919034633188[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3195660494842332366) {
  err_fun(nom_x, delta_x, out_3195660494842332366);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9117695800507574051) {
  inv_err_fun(nom_x, true_x, out_9117695800507574051);
}
void pose_H_mod_fun(double *state, double *out_2512563961972213487) {
  H_mod_fun(state, out_2512563961972213487);
}
void pose_f_fun(double *state, double dt, double *out_3966683792834956548) {
  f_fun(state,  dt, out_3966683792834956548);
}
void pose_F_fun(double *state, double dt, double *out_7240044888999870295) {
  F_fun(state,  dt, out_7240044888999870295);
}
void pose_h_4(double *state, double *unused, double *out_4545440222656485349) {
  h_4(state, unused, out_4545440222656485349);
}
void pose_H_4(double *state, double *unused, double *out_2591461062695148659) {
  H_4(state, unused, out_2591461062695148659);
}
void pose_h_10(double *state, double *unused, double *out_8787728479650501391) {
  h_10(state, unused, out_8787728479650501391);
}
void pose_H_10(double *state, double *unused, double *out_4729769667914844963) {
  H_10(state, unused, out_4729769667914844963);
}
void pose_h_13(double *state, double *unused, double *out_8519901571480423166) {
  h_13(state, unused, out_8519901571480423166);
}
void pose_H_13(double *state, double *unused, double *out_8244651802697702028) {
  H_13(state, unused, out_8244651802697702028);
}
void pose_h_14(double *state, double *unused, double *out_6148380739996014114) {
  h_14(state, unused, out_6148380739996014114);
}
void pose_H_14(double *state, double *unused, double *out_6554701919034633188) {
  H_14(state, unused, out_6554701919034633188);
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
