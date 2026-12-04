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
void err_fun(double *nom_x, double *delta_x, double *out_3627561810407203599) {
   out_3627561810407203599[0] = delta_x[0] + nom_x[0];
   out_3627561810407203599[1] = delta_x[1] + nom_x[1];
   out_3627561810407203599[2] = delta_x[2] + nom_x[2];
   out_3627561810407203599[3] = delta_x[3] + nom_x[3];
   out_3627561810407203599[4] = delta_x[4] + nom_x[4];
   out_3627561810407203599[5] = delta_x[5] + nom_x[5];
   out_3627561810407203599[6] = delta_x[6] + nom_x[6];
   out_3627561810407203599[7] = delta_x[7] + nom_x[7];
   out_3627561810407203599[8] = delta_x[8] + nom_x[8];
   out_3627561810407203599[9] = delta_x[9] + nom_x[9];
   out_3627561810407203599[10] = delta_x[10] + nom_x[10];
   out_3627561810407203599[11] = delta_x[11] + nom_x[11];
   out_3627561810407203599[12] = delta_x[12] + nom_x[12];
   out_3627561810407203599[13] = delta_x[13] + nom_x[13];
   out_3627561810407203599[14] = delta_x[14] + nom_x[14];
   out_3627561810407203599[15] = delta_x[15] + nom_x[15];
   out_3627561810407203599[16] = delta_x[16] + nom_x[16];
   out_3627561810407203599[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4235840615069646352) {
   out_4235840615069646352[0] = -nom_x[0] + true_x[0];
   out_4235840615069646352[1] = -nom_x[1] + true_x[1];
   out_4235840615069646352[2] = -nom_x[2] + true_x[2];
   out_4235840615069646352[3] = -nom_x[3] + true_x[3];
   out_4235840615069646352[4] = -nom_x[4] + true_x[4];
   out_4235840615069646352[5] = -nom_x[5] + true_x[5];
   out_4235840615069646352[6] = -nom_x[6] + true_x[6];
   out_4235840615069646352[7] = -nom_x[7] + true_x[7];
   out_4235840615069646352[8] = -nom_x[8] + true_x[8];
   out_4235840615069646352[9] = -nom_x[9] + true_x[9];
   out_4235840615069646352[10] = -nom_x[10] + true_x[10];
   out_4235840615069646352[11] = -nom_x[11] + true_x[11];
   out_4235840615069646352[12] = -nom_x[12] + true_x[12];
   out_4235840615069646352[13] = -nom_x[13] + true_x[13];
   out_4235840615069646352[14] = -nom_x[14] + true_x[14];
   out_4235840615069646352[15] = -nom_x[15] + true_x[15];
   out_4235840615069646352[16] = -nom_x[16] + true_x[16];
   out_4235840615069646352[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8436774249181341971) {
   out_8436774249181341971[0] = 1.0;
   out_8436774249181341971[1] = 0.0;
   out_8436774249181341971[2] = 0.0;
   out_8436774249181341971[3] = 0.0;
   out_8436774249181341971[4] = 0.0;
   out_8436774249181341971[5] = 0.0;
   out_8436774249181341971[6] = 0.0;
   out_8436774249181341971[7] = 0.0;
   out_8436774249181341971[8] = 0.0;
   out_8436774249181341971[9] = 0.0;
   out_8436774249181341971[10] = 0.0;
   out_8436774249181341971[11] = 0.0;
   out_8436774249181341971[12] = 0.0;
   out_8436774249181341971[13] = 0.0;
   out_8436774249181341971[14] = 0.0;
   out_8436774249181341971[15] = 0.0;
   out_8436774249181341971[16] = 0.0;
   out_8436774249181341971[17] = 0.0;
   out_8436774249181341971[18] = 0.0;
   out_8436774249181341971[19] = 1.0;
   out_8436774249181341971[20] = 0.0;
   out_8436774249181341971[21] = 0.0;
   out_8436774249181341971[22] = 0.0;
   out_8436774249181341971[23] = 0.0;
   out_8436774249181341971[24] = 0.0;
   out_8436774249181341971[25] = 0.0;
   out_8436774249181341971[26] = 0.0;
   out_8436774249181341971[27] = 0.0;
   out_8436774249181341971[28] = 0.0;
   out_8436774249181341971[29] = 0.0;
   out_8436774249181341971[30] = 0.0;
   out_8436774249181341971[31] = 0.0;
   out_8436774249181341971[32] = 0.0;
   out_8436774249181341971[33] = 0.0;
   out_8436774249181341971[34] = 0.0;
   out_8436774249181341971[35] = 0.0;
   out_8436774249181341971[36] = 0.0;
   out_8436774249181341971[37] = 0.0;
   out_8436774249181341971[38] = 1.0;
   out_8436774249181341971[39] = 0.0;
   out_8436774249181341971[40] = 0.0;
   out_8436774249181341971[41] = 0.0;
   out_8436774249181341971[42] = 0.0;
   out_8436774249181341971[43] = 0.0;
   out_8436774249181341971[44] = 0.0;
   out_8436774249181341971[45] = 0.0;
   out_8436774249181341971[46] = 0.0;
   out_8436774249181341971[47] = 0.0;
   out_8436774249181341971[48] = 0.0;
   out_8436774249181341971[49] = 0.0;
   out_8436774249181341971[50] = 0.0;
   out_8436774249181341971[51] = 0.0;
   out_8436774249181341971[52] = 0.0;
   out_8436774249181341971[53] = 0.0;
   out_8436774249181341971[54] = 0.0;
   out_8436774249181341971[55] = 0.0;
   out_8436774249181341971[56] = 0.0;
   out_8436774249181341971[57] = 1.0;
   out_8436774249181341971[58] = 0.0;
   out_8436774249181341971[59] = 0.0;
   out_8436774249181341971[60] = 0.0;
   out_8436774249181341971[61] = 0.0;
   out_8436774249181341971[62] = 0.0;
   out_8436774249181341971[63] = 0.0;
   out_8436774249181341971[64] = 0.0;
   out_8436774249181341971[65] = 0.0;
   out_8436774249181341971[66] = 0.0;
   out_8436774249181341971[67] = 0.0;
   out_8436774249181341971[68] = 0.0;
   out_8436774249181341971[69] = 0.0;
   out_8436774249181341971[70] = 0.0;
   out_8436774249181341971[71] = 0.0;
   out_8436774249181341971[72] = 0.0;
   out_8436774249181341971[73] = 0.0;
   out_8436774249181341971[74] = 0.0;
   out_8436774249181341971[75] = 0.0;
   out_8436774249181341971[76] = 1.0;
   out_8436774249181341971[77] = 0.0;
   out_8436774249181341971[78] = 0.0;
   out_8436774249181341971[79] = 0.0;
   out_8436774249181341971[80] = 0.0;
   out_8436774249181341971[81] = 0.0;
   out_8436774249181341971[82] = 0.0;
   out_8436774249181341971[83] = 0.0;
   out_8436774249181341971[84] = 0.0;
   out_8436774249181341971[85] = 0.0;
   out_8436774249181341971[86] = 0.0;
   out_8436774249181341971[87] = 0.0;
   out_8436774249181341971[88] = 0.0;
   out_8436774249181341971[89] = 0.0;
   out_8436774249181341971[90] = 0.0;
   out_8436774249181341971[91] = 0.0;
   out_8436774249181341971[92] = 0.0;
   out_8436774249181341971[93] = 0.0;
   out_8436774249181341971[94] = 0.0;
   out_8436774249181341971[95] = 1.0;
   out_8436774249181341971[96] = 0.0;
   out_8436774249181341971[97] = 0.0;
   out_8436774249181341971[98] = 0.0;
   out_8436774249181341971[99] = 0.0;
   out_8436774249181341971[100] = 0.0;
   out_8436774249181341971[101] = 0.0;
   out_8436774249181341971[102] = 0.0;
   out_8436774249181341971[103] = 0.0;
   out_8436774249181341971[104] = 0.0;
   out_8436774249181341971[105] = 0.0;
   out_8436774249181341971[106] = 0.0;
   out_8436774249181341971[107] = 0.0;
   out_8436774249181341971[108] = 0.0;
   out_8436774249181341971[109] = 0.0;
   out_8436774249181341971[110] = 0.0;
   out_8436774249181341971[111] = 0.0;
   out_8436774249181341971[112] = 0.0;
   out_8436774249181341971[113] = 0.0;
   out_8436774249181341971[114] = 1.0;
   out_8436774249181341971[115] = 0.0;
   out_8436774249181341971[116] = 0.0;
   out_8436774249181341971[117] = 0.0;
   out_8436774249181341971[118] = 0.0;
   out_8436774249181341971[119] = 0.0;
   out_8436774249181341971[120] = 0.0;
   out_8436774249181341971[121] = 0.0;
   out_8436774249181341971[122] = 0.0;
   out_8436774249181341971[123] = 0.0;
   out_8436774249181341971[124] = 0.0;
   out_8436774249181341971[125] = 0.0;
   out_8436774249181341971[126] = 0.0;
   out_8436774249181341971[127] = 0.0;
   out_8436774249181341971[128] = 0.0;
   out_8436774249181341971[129] = 0.0;
   out_8436774249181341971[130] = 0.0;
   out_8436774249181341971[131] = 0.0;
   out_8436774249181341971[132] = 0.0;
   out_8436774249181341971[133] = 1.0;
   out_8436774249181341971[134] = 0.0;
   out_8436774249181341971[135] = 0.0;
   out_8436774249181341971[136] = 0.0;
   out_8436774249181341971[137] = 0.0;
   out_8436774249181341971[138] = 0.0;
   out_8436774249181341971[139] = 0.0;
   out_8436774249181341971[140] = 0.0;
   out_8436774249181341971[141] = 0.0;
   out_8436774249181341971[142] = 0.0;
   out_8436774249181341971[143] = 0.0;
   out_8436774249181341971[144] = 0.0;
   out_8436774249181341971[145] = 0.0;
   out_8436774249181341971[146] = 0.0;
   out_8436774249181341971[147] = 0.0;
   out_8436774249181341971[148] = 0.0;
   out_8436774249181341971[149] = 0.0;
   out_8436774249181341971[150] = 0.0;
   out_8436774249181341971[151] = 0.0;
   out_8436774249181341971[152] = 1.0;
   out_8436774249181341971[153] = 0.0;
   out_8436774249181341971[154] = 0.0;
   out_8436774249181341971[155] = 0.0;
   out_8436774249181341971[156] = 0.0;
   out_8436774249181341971[157] = 0.0;
   out_8436774249181341971[158] = 0.0;
   out_8436774249181341971[159] = 0.0;
   out_8436774249181341971[160] = 0.0;
   out_8436774249181341971[161] = 0.0;
   out_8436774249181341971[162] = 0.0;
   out_8436774249181341971[163] = 0.0;
   out_8436774249181341971[164] = 0.0;
   out_8436774249181341971[165] = 0.0;
   out_8436774249181341971[166] = 0.0;
   out_8436774249181341971[167] = 0.0;
   out_8436774249181341971[168] = 0.0;
   out_8436774249181341971[169] = 0.0;
   out_8436774249181341971[170] = 0.0;
   out_8436774249181341971[171] = 1.0;
   out_8436774249181341971[172] = 0.0;
   out_8436774249181341971[173] = 0.0;
   out_8436774249181341971[174] = 0.0;
   out_8436774249181341971[175] = 0.0;
   out_8436774249181341971[176] = 0.0;
   out_8436774249181341971[177] = 0.0;
   out_8436774249181341971[178] = 0.0;
   out_8436774249181341971[179] = 0.0;
   out_8436774249181341971[180] = 0.0;
   out_8436774249181341971[181] = 0.0;
   out_8436774249181341971[182] = 0.0;
   out_8436774249181341971[183] = 0.0;
   out_8436774249181341971[184] = 0.0;
   out_8436774249181341971[185] = 0.0;
   out_8436774249181341971[186] = 0.0;
   out_8436774249181341971[187] = 0.0;
   out_8436774249181341971[188] = 0.0;
   out_8436774249181341971[189] = 0.0;
   out_8436774249181341971[190] = 1.0;
   out_8436774249181341971[191] = 0.0;
   out_8436774249181341971[192] = 0.0;
   out_8436774249181341971[193] = 0.0;
   out_8436774249181341971[194] = 0.0;
   out_8436774249181341971[195] = 0.0;
   out_8436774249181341971[196] = 0.0;
   out_8436774249181341971[197] = 0.0;
   out_8436774249181341971[198] = 0.0;
   out_8436774249181341971[199] = 0.0;
   out_8436774249181341971[200] = 0.0;
   out_8436774249181341971[201] = 0.0;
   out_8436774249181341971[202] = 0.0;
   out_8436774249181341971[203] = 0.0;
   out_8436774249181341971[204] = 0.0;
   out_8436774249181341971[205] = 0.0;
   out_8436774249181341971[206] = 0.0;
   out_8436774249181341971[207] = 0.0;
   out_8436774249181341971[208] = 0.0;
   out_8436774249181341971[209] = 1.0;
   out_8436774249181341971[210] = 0.0;
   out_8436774249181341971[211] = 0.0;
   out_8436774249181341971[212] = 0.0;
   out_8436774249181341971[213] = 0.0;
   out_8436774249181341971[214] = 0.0;
   out_8436774249181341971[215] = 0.0;
   out_8436774249181341971[216] = 0.0;
   out_8436774249181341971[217] = 0.0;
   out_8436774249181341971[218] = 0.0;
   out_8436774249181341971[219] = 0.0;
   out_8436774249181341971[220] = 0.0;
   out_8436774249181341971[221] = 0.0;
   out_8436774249181341971[222] = 0.0;
   out_8436774249181341971[223] = 0.0;
   out_8436774249181341971[224] = 0.0;
   out_8436774249181341971[225] = 0.0;
   out_8436774249181341971[226] = 0.0;
   out_8436774249181341971[227] = 0.0;
   out_8436774249181341971[228] = 1.0;
   out_8436774249181341971[229] = 0.0;
   out_8436774249181341971[230] = 0.0;
   out_8436774249181341971[231] = 0.0;
   out_8436774249181341971[232] = 0.0;
   out_8436774249181341971[233] = 0.0;
   out_8436774249181341971[234] = 0.0;
   out_8436774249181341971[235] = 0.0;
   out_8436774249181341971[236] = 0.0;
   out_8436774249181341971[237] = 0.0;
   out_8436774249181341971[238] = 0.0;
   out_8436774249181341971[239] = 0.0;
   out_8436774249181341971[240] = 0.0;
   out_8436774249181341971[241] = 0.0;
   out_8436774249181341971[242] = 0.0;
   out_8436774249181341971[243] = 0.0;
   out_8436774249181341971[244] = 0.0;
   out_8436774249181341971[245] = 0.0;
   out_8436774249181341971[246] = 0.0;
   out_8436774249181341971[247] = 1.0;
   out_8436774249181341971[248] = 0.0;
   out_8436774249181341971[249] = 0.0;
   out_8436774249181341971[250] = 0.0;
   out_8436774249181341971[251] = 0.0;
   out_8436774249181341971[252] = 0.0;
   out_8436774249181341971[253] = 0.0;
   out_8436774249181341971[254] = 0.0;
   out_8436774249181341971[255] = 0.0;
   out_8436774249181341971[256] = 0.0;
   out_8436774249181341971[257] = 0.0;
   out_8436774249181341971[258] = 0.0;
   out_8436774249181341971[259] = 0.0;
   out_8436774249181341971[260] = 0.0;
   out_8436774249181341971[261] = 0.0;
   out_8436774249181341971[262] = 0.0;
   out_8436774249181341971[263] = 0.0;
   out_8436774249181341971[264] = 0.0;
   out_8436774249181341971[265] = 0.0;
   out_8436774249181341971[266] = 1.0;
   out_8436774249181341971[267] = 0.0;
   out_8436774249181341971[268] = 0.0;
   out_8436774249181341971[269] = 0.0;
   out_8436774249181341971[270] = 0.0;
   out_8436774249181341971[271] = 0.0;
   out_8436774249181341971[272] = 0.0;
   out_8436774249181341971[273] = 0.0;
   out_8436774249181341971[274] = 0.0;
   out_8436774249181341971[275] = 0.0;
   out_8436774249181341971[276] = 0.0;
   out_8436774249181341971[277] = 0.0;
   out_8436774249181341971[278] = 0.0;
   out_8436774249181341971[279] = 0.0;
   out_8436774249181341971[280] = 0.0;
   out_8436774249181341971[281] = 0.0;
   out_8436774249181341971[282] = 0.0;
   out_8436774249181341971[283] = 0.0;
   out_8436774249181341971[284] = 0.0;
   out_8436774249181341971[285] = 1.0;
   out_8436774249181341971[286] = 0.0;
   out_8436774249181341971[287] = 0.0;
   out_8436774249181341971[288] = 0.0;
   out_8436774249181341971[289] = 0.0;
   out_8436774249181341971[290] = 0.0;
   out_8436774249181341971[291] = 0.0;
   out_8436774249181341971[292] = 0.0;
   out_8436774249181341971[293] = 0.0;
   out_8436774249181341971[294] = 0.0;
   out_8436774249181341971[295] = 0.0;
   out_8436774249181341971[296] = 0.0;
   out_8436774249181341971[297] = 0.0;
   out_8436774249181341971[298] = 0.0;
   out_8436774249181341971[299] = 0.0;
   out_8436774249181341971[300] = 0.0;
   out_8436774249181341971[301] = 0.0;
   out_8436774249181341971[302] = 0.0;
   out_8436774249181341971[303] = 0.0;
   out_8436774249181341971[304] = 1.0;
   out_8436774249181341971[305] = 0.0;
   out_8436774249181341971[306] = 0.0;
   out_8436774249181341971[307] = 0.0;
   out_8436774249181341971[308] = 0.0;
   out_8436774249181341971[309] = 0.0;
   out_8436774249181341971[310] = 0.0;
   out_8436774249181341971[311] = 0.0;
   out_8436774249181341971[312] = 0.0;
   out_8436774249181341971[313] = 0.0;
   out_8436774249181341971[314] = 0.0;
   out_8436774249181341971[315] = 0.0;
   out_8436774249181341971[316] = 0.0;
   out_8436774249181341971[317] = 0.0;
   out_8436774249181341971[318] = 0.0;
   out_8436774249181341971[319] = 0.0;
   out_8436774249181341971[320] = 0.0;
   out_8436774249181341971[321] = 0.0;
   out_8436774249181341971[322] = 0.0;
   out_8436774249181341971[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1635093949027599201) {
   out_1635093949027599201[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1635093949027599201[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1635093949027599201[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1635093949027599201[3] = dt*state[12] + state[3];
   out_1635093949027599201[4] = dt*state[13] + state[4];
   out_1635093949027599201[5] = dt*state[14] + state[5];
   out_1635093949027599201[6] = state[6];
   out_1635093949027599201[7] = state[7];
   out_1635093949027599201[8] = state[8];
   out_1635093949027599201[9] = state[9];
   out_1635093949027599201[10] = state[10];
   out_1635093949027599201[11] = state[11];
   out_1635093949027599201[12] = state[12];
   out_1635093949027599201[13] = state[13];
   out_1635093949027599201[14] = state[14];
   out_1635093949027599201[15] = state[15];
   out_1635093949027599201[16] = state[16];
   out_1635093949027599201[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4807100352013608081) {
   out_4807100352013608081[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4807100352013608081[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4807100352013608081[2] = 0;
   out_4807100352013608081[3] = 0;
   out_4807100352013608081[4] = 0;
   out_4807100352013608081[5] = 0;
   out_4807100352013608081[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4807100352013608081[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4807100352013608081[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4807100352013608081[9] = 0;
   out_4807100352013608081[10] = 0;
   out_4807100352013608081[11] = 0;
   out_4807100352013608081[12] = 0;
   out_4807100352013608081[13] = 0;
   out_4807100352013608081[14] = 0;
   out_4807100352013608081[15] = 0;
   out_4807100352013608081[16] = 0;
   out_4807100352013608081[17] = 0;
   out_4807100352013608081[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4807100352013608081[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4807100352013608081[20] = 0;
   out_4807100352013608081[21] = 0;
   out_4807100352013608081[22] = 0;
   out_4807100352013608081[23] = 0;
   out_4807100352013608081[24] = 0;
   out_4807100352013608081[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4807100352013608081[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4807100352013608081[27] = 0;
   out_4807100352013608081[28] = 0;
   out_4807100352013608081[29] = 0;
   out_4807100352013608081[30] = 0;
   out_4807100352013608081[31] = 0;
   out_4807100352013608081[32] = 0;
   out_4807100352013608081[33] = 0;
   out_4807100352013608081[34] = 0;
   out_4807100352013608081[35] = 0;
   out_4807100352013608081[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4807100352013608081[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4807100352013608081[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4807100352013608081[39] = 0;
   out_4807100352013608081[40] = 0;
   out_4807100352013608081[41] = 0;
   out_4807100352013608081[42] = 0;
   out_4807100352013608081[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4807100352013608081[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4807100352013608081[45] = 0;
   out_4807100352013608081[46] = 0;
   out_4807100352013608081[47] = 0;
   out_4807100352013608081[48] = 0;
   out_4807100352013608081[49] = 0;
   out_4807100352013608081[50] = 0;
   out_4807100352013608081[51] = 0;
   out_4807100352013608081[52] = 0;
   out_4807100352013608081[53] = 0;
   out_4807100352013608081[54] = 0;
   out_4807100352013608081[55] = 0;
   out_4807100352013608081[56] = 0;
   out_4807100352013608081[57] = 1;
   out_4807100352013608081[58] = 0;
   out_4807100352013608081[59] = 0;
   out_4807100352013608081[60] = 0;
   out_4807100352013608081[61] = 0;
   out_4807100352013608081[62] = 0;
   out_4807100352013608081[63] = 0;
   out_4807100352013608081[64] = 0;
   out_4807100352013608081[65] = 0;
   out_4807100352013608081[66] = dt;
   out_4807100352013608081[67] = 0;
   out_4807100352013608081[68] = 0;
   out_4807100352013608081[69] = 0;
   out_4807100352013608081[70] = 0;
   out_4807100352013608081[71] = 0;
   out_4807100352013608081[72] = 0;
   out_4807100352013608081[73] = 0;
   out_4807100352013608081[74] = 0;
   out_4807100352013608081[75] = 0;
   out_4807100352013608081[76] = 1;
   out_4807100352013608081[77] = 0;
   out_4807100352013608081[78] = 0;
   out_4807100352013608081[79] = 0;
   out_4807100352013608081[80] = 0;
   out_4807100352013608081[81] = 0;
   out_4807100352013608081[82] = 0;
   out_4807100352013608081[83] = 0;
   out_4807100352013608081[84] = 0;
   out_4807100352013608081[85] = dt;
   out_4807100352013608081[86] = 0;
   out_4807100352013608081[87] = 0;
   out_4807100352013608081[88] = 0;
   out_4807100352013608081[89] = 0;
   out_4807100352013608081[90] = 0;
   out_4807100352013608081[91] = 0;
   out_4807100352013608081[92] = 0;
   out_4807100352013608081[93] = 0;
   out_4807100352013608081[94] = 0;
   out_4807100352013608081[95] = 1;
   out_4807100352013608081[96] = 0;
   out_4807100352013608081[97] = 0;
   out_4807100352013608081[98] = 0;
   out_4807100352013608081[99] = 0;
   out_4807100352013608081[100] = 0;
   out_4807100352013608081[101] = 0;
   out_4807100352013608081[102] = 0;
   out_4807100352013608081[103] = 0;
   out_4807100352013608081[104] = dt;
   out_4807100352013608081[105] = 0;
   out_4807100352013608081[106] = 0;
   out_4807100352013608081[107] = 0;
   out_4807100352013608081[108] = 0;
   out_4807100352013608081[109] = 0;
   out_4807100352013608081[110] = 0;
   out_4807100352013608081[111] = 0;
   out_4807100352013608081[112] = 0;
   out_4807100352013608081[113] = 0;
   out_4807100352013608081[114] = 1;
   out_4807100352013608081[115] = 0;
   out_4807100352013608081[116] = 0;
   out_4807100352013608081[117] = 0;
   out_4807100352013608081[118] = 0;
   out_4807100352013608081[119] = 0;
   out_4807100352013608081[120] = 0;
   out_4807100352013608081[121] = 0;
   out_4807100352013608081[122] = 0;
   out_4807100352013608081[123] = 0;
   out_4807100352013608081[124] = 0;
   out_4807100352013608081[125] = 0;
   out_4807100352013608081[126] = 0;
   out_4807100352013608081[127] = 0;
   out_4807100352013608081[128] = 0;
   out_4807100352013608081[129] = 0;
   out_4807100352013608081[130] = 0;
   out_4807100352013608081[131] = 0;
   out_4807100352013608081[132] = 0;
   out_4807100352013608081[133] = 1;
   out_4807100352013608081[134] = 0;
   out_4807100352013608081[135] = 0;
   out_4807100352013608081[136] = 0;
   out_4807100352013608081[137] = 0;
   out_4807100352013608081[138] = 0;
   out_4807100352013608081[139] = 0;
   out_4807100352013608081[140] = 0;
   out_4807100352013608081[141] = 0;
   out_4807100352013608081[142] = 0;
   out_4807100352013608081[143] = 0;
   out_4807100352013608081[144] = 0;
   out_4807100352013608081[145] = 0;
   out_4807100352013608081[146] = 0;
   out_4807100352013608081[147] = 0;
   out_4807100352013608081[148] = 0;
   out_4807100352013608081[149] = 0;
   out_4807100352013608081[150] = 0;
   out_4807100352013608081[151] = 0;
   out_4807100352013608081[152] = 1;
   out_4807100352013608081[153] = 0;
   out_4807100352013608081[154] = 0;
   out_4807100352013608081[155] = 0;
   out_4807100352013608081[156] = 0;
   out_4807100352013608081[157] = 0;
   out_4807100352013608081[158] = 0;
   out_4807100352013608081[159] = 0;
   out_4807100352013608081[160] = 0;
   out_4807100352013608081[161] = 0;
   out_4807100352013608081[162] = 0;
   out_4807100352013608081[163] = 0;
   out_4807100352013608081[164] = 0;
   out_4807100352013608081[165] = 0;
   out_4807100352013608081[166] = 0;
   out_4807100352013608081[167] = 0;
   out_4807100352013608081[168] = 0;
   out_4807100352013608081[169] = 0;
   out_4807100352013608081[170] = 0;
   out_4807100352013608081[171] = 1;
   out_4807100352013608081[172] = 0;
   out_4807100352013608081[173] = 0;
   out_4807100352013608081[174] = 0;
   out_4807100352013608081[175] = 0;
   out_4807100352013608081[176] = 0;
   out_4807100352013608081[177] = 0;
   out_4807100352013608081[178] = 0;
   out_4807100352013608081[179] = 0;
   out_4807100352013608081[180] = 0;
   out_4807100352013608081[181] = 0;
   out_4807100352013608081[182] = 0;
   out_4807100352013608081[183] = 0;
   out_4807100352013608081[184] = 0;
   out_4807100352013608081[185] = 0;
   out_4807100352013608081[186] = 0;
   out_4807100352013608081[187] = 0;
   out_4807100352013608081[188] = 0;
   out_4807100352013608081[189] = 0;
   out_4807100352013608081[190] = 1;
   out_4807100352013608081[191] = 0;
   out_4807100352013608081[192] = 0;
   out_4807100352013608081[193] = 0;
   out_4807100352013608081[194] = 0;
   out_4807100352013608081[195] = 0;
   out_4807100352013608081[196] = 0;
   out_4807100352013608081[197] = 0;
   out_4807100352013608081[198] = 0;
   out_4807100352013608081[199] = 0;
   out_4807100352013608081[200] = 0;
   out_4807100352013608081[201] = 0;
   out_4807100352013608081[202] = 0;
   out_4807100352013608081[203] = 0;
   out_4807100352013608081[204] = 0;
   out_4807100352013608081[205] = 0;
   out_4807100352013608081[206] = 0;
   out_4807100352013608081[207] = 0;
   out_4807100352013608081[208] = 0;
   out_4807100352013608081[209] = 1;
   out_4807100352013608081[210] = 0;
   out_4807100352013608081[211] = 0;
   out_4807100352013608081[212] = 0;
   out_4807100352013608081[213] = 0;
   out_4807100352013608081[214] = 0;
   out_4807100352013608081[215] = 0;
   out_4807100352013608081[216] = 0;
   out_4807100352013608081[217] = 0;
   out_4807100352013608081[218] = 0;
   out_4807100352013608081[219] = 0;
   out_4807100352013608081[220] = 0;
   out_4807100352013608081[221] = 0;
   out_4807100352013608081[222] = 0;
   out_4807100352013608081[223] = 0;
   out_4807100352013608081[224] = 0;
   out_4807100352013608081[225] = 0;
   out_4807100352013608081[226] = 0;
   out_4807100352013608081[227] = 0;
   out_4807100352013608081[228] = 1;
   out_4807100352013608081[229] = 0;
   out_4807100352013608081[230] = 0;
   out_4807100352013608081[231] = 0;
   out_4807100352013608081[232] = 0;
   out_4807100352013608081[233] = 0;
   out_4807100352013608081[234] = 0;
   out_4807100352013608081[235] = 0;
   out_4807100352013608081[236] = 0;
   out_4807100352013608081[237] = 0;
   out_4807100352013608081[238] = 0;
   out_4807100352013608081[239] = 0;
   out_4807100352013608081[240] = 0;
   out_4807100352013608081[241] = 0;
   out_4807100352013608081[242] = 0;
   out_4807100352013608081[243] = 0;
   out_4807100352013608081[244] = 0;
   out_4807100352013608081[245] = 0;
   out_4807100352013608081[246] = 0;
   out_4807100352013608081[247] = 1;
   out_4807100352013608081[248] = 0;
   out_4807100352013608081[249] = 0;
   out_4807100352013608081[250] = 0;
   out_4807100352013608081[251] = 0;
   out_4807100352013608081[252] = 0;
   out_4807100352013608081[253] = 0;
   out_4807100352013608081[254] = 0;
   out_4807100352013608081[255] = 0;
   out_4807100352013608081[256] = 0;
   out_4807100352013608081[257] = 0;
   out_4807100352013608081[258] = 0;
   out_4807100352013608081[259] = 0;
   out_4807100352013608081[260] = 0;
   out_4807100352013608081[261] = 0;
   out_4807100352013608081[262] = 0;
   out_4807100352013608081[263] = 0;
   out_4807100352013608081[264] = 0;
   out_4807100352013608081[265] = 0;
   out_4807100352013608081[266] = 1;
   out_4807100352013608081[267] = 0;
   out_4807100352013608081[268] = 0;
   out_4807100352013608081[269] = 0;
   out_4807100352013608081[270] = 0;
   out_4807100352013608081[271] = 0;
   out_4807100352013608081[272] = 0;
   out_4807100352013608081[273] = 0;
   out_4807100352013608081[274] = 0;
   out_4807100352013608081[275] = 0;
   out_4807100352013608081[276] = 0;
   out_4807100352013608081[277] = 0;
   out_4807100352013608081[278] = 0;
   out_4807100352013608081[279] = 0;
   out_4807100352013608081[280] = 0;
   out_4807100352013608081[281] = 0;
   out_4807100352013608081[282] = 0;
   out_4807100352013608081[283] = 0;
   out_4807100352013608081[284] = 0;
   out_4807100352013608081[285] = 1;
   out_4807100352013608081[286] = 0;
   out_4807100352013608081[287] = 0;
   out_4807100352013608081[288] = 0;
   out_4807100352013608081[289] = 0;
   out_4807100352013608081[290] = 0;
   out_4807100352013608081[291] = 0;
   out_4807100352013608081[292] = 0;
   out_4807100352013608081[293] = 0;
   out_4807100352013608081[294] = 0;
   out_4807100352013608081[295] = 0;
   out_4807100352013608081[296] = 0;
   out_4807100352013608081[297] = 0;
   out_4807100352013608081[298] = 0;
   out_4807100352013608081[299] = 0;
   out_4807100352013608081[300] = 0;
   out_4807100352013608081[301] = 0;
   out_4807100352013608081[302] = 0;
   out_4807100352013608081[303] = 0;
   out_4807100352013608081[304] = 1;
   out_4807100352013608081[305] = 0;
   out_4807100352013608081[306] = 0;
   out_4807100352013608081[307] = 0;
   out_4807100352013608081[308] = 0;
   out_4807100352013608081[309] = 0;
   out_4807100352013608081[310] = 0;
   out_4807100352013608081[311] = 0;
   out_4807100352013608081[312] = 0;
   out_4807100352013608081[313] = 0;
   out_4807100352013608081[314] = 0;
   out_4807100352013608081[315] = 0;
   out_4807100352013608081[316] = 0;
   out_4807100352013608081[317] = 0;
   out_4807100352013608081[318] = 0;
   out_4807100352013608081[319] = 0;
   out_4807100352013608081[320] = 0;
   out_4807100352013608081[321] = 0;
   out_4807100352013608081[322] = 0;
   out_4807100352013608081[323] = 1;
}
void h_4(double *state, double *unused, double *out_2132254572126792765) {
   out_2132254572126792765[0] = state[6] + state[9];
   out_2132254572126792765[1] = state[7] + state[10];
   out_2132254572126792765[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5162552170390392718) {
   out_5162552170390392718[0] = 0;
   out_5162552170390392718[1] = 0;
   out_5162552170390392718[2] = 0;
   out_5162552170390392718[3] = 0;
   out_5162552170390392718[4] = 0;
   out_5162552170390392718[5] = 0;
   out_5162552170390392718[6] = 1;
   out_5162552170390392718[7] = 0;
   out_5162552170390392718[8] = 0;
   out_5162552170390392718[9] = 1;
   out_5162552170390392718[10] = 0;
   out_5162552170390392718[11] = 0;
   out_5162552170390392718[12] = 0;
   out_5162552170390392718[13] = 0;
   out_5162552170390392718[14] = 0;
   out_5162552170390392718[15] = 0;
   out_5162552170390392718[16] = 0;
   out_5162552170390392718[17] = 0;
   out_5162552170390392718[18] = 0;
   out_5162552170390392718[19] = 0;
   out_5162552170390392718[20] = 0;
   out_5162552170390392718[21] = 0;
   out_5162552170390392718[22] = 0;
   out_5162552170390392718[23] = 0;
   out_5162552170390392718[24] = 0;
   out_5162552170390392718[25] = 1;
   out_5162552170390392718[26] = 0;
   out_5162552170390392718[27] = 0;
   out_5162552170390392718[28] = 1;
   out_5162552170390392718[29] = 0;
   out_5162552170390392718[30] = 0;
   out_5162552170390392718[31] = 0;
   out_5162552170390392718[32] = 0;
   out_5162552170390392718[33] = 0;
   out_5162552170390392718[34] = 0;
   out_5162552170390392718[35] = 0;
   out_5162552170390392718[36] = 0;
   out_5162552170390392718[37] = 0;
   out_5162552170390392718[38] = 0;
   out_5162552170390392718[39] = 0;
   out_5162552170390392718[40] = 0;
   out_5162552170390392718[41] = 0;
   out_5162552170390392718[42] = 0;
   out_5162552170390392718[43] = 0;
   out_5162552170390392718[44] = 1;
   out_5162552170390392718[45] = 0;
   out_5162552170390392718[46] = 0;
   out_5162552170390392718[47] = 1;
   out_5162552170390392718[48] = 0;
   out_5162552170390392718[49] = 0;
   out_5162552170390392718[50] = 0;
   out_5162552170390392718[51] = 0;
   out_5162552170390392718[52] = 0;
   out_5162552170390392718[53] = 0;
}
void h_10(double *state, double *unused, double *out_8535717548361904694) {
   out_8535717548361904694[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8535717548361904694[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8535717548361904694[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2100648125500419584) {
   out_2100648125500419584[0] = 0;
   out_2100648125500419584[1] = 9.8100000000000005*cos(state[1]);
   out_2100648125500419584[2] = 0;
   out_2100648125500419584[3] = 0;
   out_2100648125500419584[4] = -state[8];
   out_2100648125500419584[5] = state[7];
   out_2100648125500419584[6] = 0;
   out_2100648125500419584[7] = state[5];
   out_2100648125500419584[8] = -state[4];
   out_2100648125500419584[9] = 0;
   out_2100648125500419584[10] = 0;
   out_2100648125500419584[11] = 0;
   out_2100648125500419584[12] = 1;
   out_2100648125500419584[13] = 0;
   out_2100648125500419584[14] = 0;
   out_2100648125500419584[15] = 1;
   out_2100648125500419584[16] = 0;
   out_2100648125500419584[17] = 0;
   out_2100648125500419584[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2100648125500419584[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2100648125500419584[20] = 0;
   out_2100648125500419584[21] = state[8];
   out_2100648125500419584[22] = 0;
   out_2100648125500419584[23] = -state[6];
   out_2100648125500419584[24] = -state[5];
   out_2100648125500419584[25] = 0;
   out_2100648125500419584[26] = state[3];
   out_2100648125500419584[27] = 0;
   out_2100648125500419584[28] = 0;
   out_2100648125500419584[29] = 0;
   out_2100648125500419584[30] = 0;
   out_2100648125500419584[31] = 1;
   out_2100648125500419584[32] = 0;
   out_2100648125500419584[33] = 0;
   out_2100648125500419584[34] = 1;
   out_2100648125500419584[35] = 0;
   out_2100648125500419584[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2100648125500419584[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2100648125500419584[38] = 0;
   out_2100648125500419584[39] = -state[7];
   out_2100648125500419584[40] = state[6];
   out_2100648125500419584[41] = 0;
   out_2100648125500419584[42] = state[4];
   out_2100648125500419584[43] = -state[3];
   out_2100648125500419584[44] = 0;
   out_2100648125500419584[45] = 0;
   out_2100648125500419584[46] = 0;
   out_2100648125500419584[47] = 0;
   out_2100648125500419584[48] = 0;
   out_2100648125500419584[49] = 0;
   out_2100648125500419584[50] = 1;
   out_2100648125500419584[51] = 0;
   out_2100648125500419584[52] = 0;
   out_2100648125500419584[53] = 1;
}
void h_13(double *state, double *unused, double *out_2882569950366107036) {
   out_2882569950366107036[0] = state[3];
   out_2882569950366107036[1] = state[4];
   out_2882569950366107036[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8374825995722725519) {
   out_8374825995722725519[0] = 0;
   out_8374825995722725519[1] = 0;
   out_8374825995722725519[2] = 0;
   out_8374825995722725519[3] = 1;
   out_8374825995722725519[4] = 0;
   out_8374825995722725519[5] = 0;
   out_8374825995722725519[6] = 0;
   out_8374825995722725519[7] = 0;
   out_8374825995722725519[8] = 0;
   out_8374825995722725519[9] = 0;
   out_8374825995722725519[10] = 0;
   out_8374825995722725519[11] = 0;
   out_8374825995722725519[12] = 0;
   out_8374825995722725519[13] = 0;
   out_8374825995722725519[14] = 0;
   out_8374825995722725519[15] = 0;
   out_8374825995722725519[16] = 0;
   out_8374825995722725519[17] = 0;
   out_8374825995722725519[18] = 0;
   out_8374825995722725519[19] = 0;
   out_8374825995722725519[20] = 0;
   out_8374825995722725519[21] = 0;
   out_8374825995722725519[22] = 1;
   out_8374825995722725519[23] = 0;
   out_8374825995722725519[24] = 0;
   out_8374825995722725519[25] = 0;
   out_8374825995722725519[26] = 0;
   out_8374825995722725519[27] = 0;
   out_8374825995722725519[28] = 0;
   out_8374825995722725519[29] = 0;
   out_8374825995722725519[30] = 0;
   out_8374825995722725519[31] = 0;
   out_8374825995722725519[32] = 0;
   out_8374825995722725519[33] = 0;
   out_8374825995722725519[34] = 0;
   out_8374825995722725519[35] = 0;
   out_8374825995722725519[36] = 0;
   out_8374825995722725519[37] = 0;
   out_8374825995722725519[38] = 0;
   out_8374825995722725519[39] = 0;
   out_8374825995722725519[40] = 0;
   out_8374825995722725519[41] = 1;
   out_8374825995722725519[42] = 0;
   out_8374825995722725519[43] = 0;
   out_8374825995722725519[44] = 0;
   out_8374825995722725519[45] = 0;
   out_8374825995722725519[46] = 0;
   out_8374825995722725519[47] = 0;
   out_8374825995722725519[48] = 0;
   out_8374825995722725519[49] = 0;
   out_8374825995722725519[50] = 0;
   out_8374825995722725519[51] = 0;
   out_8374825995722725519[52] = 0;
   out_8374825995722725519[53] = 0;
}
void h_14(double *state, double *unused, double *out_3639084296391654235) {
   out_3639084296391654235[0] = state[6];
   out_3639084296391654235[1] = state[7];
   out_3639084296391654235[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9125793026729877247) {
   out_9125793026729877247[0] = 0;
   out_9125793026729877247[1] = 0;
   out_9125793026729877247[2] = 0;
   out_9125793026729877247[3] = 0;
   out_9125793026729877247[4] = 0;
   out_9125793026729877247[5] = 0;
   out_9125793026729877247[6] = 1;
   out_9125793026729877247[7] = 0;
   out_9125793026729877247[8] = 0;
   out_9125793026729877247[9] = 0;
   out_9125793026729877247[10] = 0;
   out_9125793026729877247[11] = 0;
   out_9125793026729877247[12] = 0;
   out_9125793026729877247[13] = 0;
   out_9125793026729877247[14] = 0;
   out_9125793026729877247[15] = 0;
   out_9125793026729877247[16] = 0;
   out_9125793026729877247[17] = 0;
   out_9125793026729877247[18] = 0;
   out_9125793026729877247[19] = 0;
   out_9125793026729877247[20] = 0;
   out_9125793026729877247[21] = 0;
   out_9125793026729877247[22] = 0;
   out_9125793026729877247[23] = 0;
   out_9125793026729877247[24] = 0;
   out_9125793026729877247[25] = 1;
   out_9125793026729877247[26] = 0;
   out_9125793026729877247[27] = 0;
   out_9125793026729877247[28] = 0;
   out_9125793026729877247[29] = 0;
   out_9125793026729877247[30] = 0;
   out_9125793026729877247[31] = 0;
   out_9125793026729877247[32] = 0;
   out_9125793026729877247[33] = 0;
   out_9125793026729877247[34] = 0;
   out_9125793026729877247[35] = 0;
   out_9125793026729877247[36] = 0;
   out_9125793026729877247[37] = 0;
   out_9125793026729877247[38] = 0;
   out_9125793026729877247[39] = 0;
   out_9125793026729877247[40] = 0;
   out_9125793026729877247[41] = 0;
   out_9125793026729877247[42] = 0;
   out_9125793026729877247[43] = 0;
   out_9125793026729877247[44] = 1;
   out_9125793026729877247[45] = 0;
   out_9125793026729877247[46] = 0;
   out_9125793026729877247[47] = 0;
   out_9125793026729877247[48] = 0;
   out_9125793026729877247[49] = 0;
   out_9125793026729877247[50] = 0;
   out_9125793026729877247[51] = 0;
   out_9125793026729877247[52] = 0;
   out_9125793026729877247[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3627561810407203599) {
  err_fun(nom_x, delta_x, out_3627561810407203599);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4235840615069646352) {
  inv_err_fun(nom_x, true_x, out_4235840615069646352);
}
void pose_H_mod_fun(double *state, double *out_8436774249181341971) {
  H_mod_fun(state, out_8436774249181341971);
}
void pose_f_fun(double *state, double dt, double *out_1635093949027599201) {
  f_fun(state,  dt, out_1635093949027599201);
}
void pose_F_fun(double *state, double dt, double *out_4807100352013608081) {
  F_fun(state,  dt, out_4807100352013608081);
}
void pose_h_4(double *state, double *unused, double *out_2132254572126792765) {
  h_4(state, unused, out_2132254572126792765);
}
void pose_H_4(double *state, double *unused, double *out_5162552170390392718) {
  H_4(state, unused, out_5162552170390392718);
}
void pose_h_10(double *state, double *unused, double *out_8535717548361904694) {
  h_10(state, unused, out_8535717548361904694);
}
void pose_H_10(double *state, double *unused, double *out_2100648125500419584) {
  H_10(state, unused, out_2100648125500419584);
}
void pose_h_13(double *state, double *unused, double *out_2882569950366107036) {
  h_13(state, unused, out_2882569950366107036);
}
void pose_H_13(double *state, double *unused, double *out_8374825995722725519) {
  H_13(state, unused, out_8374825995722725519);
}
void pose_h_14(double *state, double *unused, double *out_3639084296391654235) {
  h_14(state, unused, out_3639084296391654235);
}
void pose_H_14(double *state, double *unused, double *out_9125793026729877247) {
  H_14(state, unused, out_9125793026729877247);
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
