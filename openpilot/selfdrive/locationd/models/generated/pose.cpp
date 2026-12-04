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
void err_fun(double *nom_x, double *delta_x, double *out_342512457886391952) {
   out_342512457886391952[0] = delta_x[0] + nom_x[0];
   out_342512457886391952[1] = delta_x[1] + nom_x[1];
   out_342512457886391952[2] = delta_x[2] + nom_x[2];
   out_342512457886391952[3] = delta_x[3] + nom_x[3];
   out_342512457886391952[4] = delta_x[4] + nom_x[4];
   out_342512457886391952[5] = delta_x[5] + nom_x[5];
   out_342512457886391952[6] = delta_x[6] + nom_x[6];
   out_342512457886391952[7] = delta_x[7] + nom_x[7];
   out_342512457886391952[8] = delta_x[8] + nom_x[8];
   out_342512457886391952[9] = delta_x[9] + nom_x[9];
   out_342512457886391952[10] = delta_x[10] + nom_x[10];
   out_342512457886391952[11] = delta_x[11] + nom_x[11];
   out_342512457886391952[12] = delta_x[12] + nom_x[12];
   out_342512457886391952[13] = delta_x[13] + nom_x[13];
   out_342512457886391952[14] = delta_x[14] + nom_x[14];
   out_342512457886391952[15] = delta_x[15] + nom_x[15];
   out_342512457886391952[16] = delta_x[16] + nom_x[16];
   out_342512457886391952[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7889067351301155348) {
   out_7889067351301155348[0] = -nom_x[0] + true_x[0];
   out_7889067351301155348[1] = -nom_x[1] + true_x[1];
   out_7889067351301155348[2] = -nom_x[2] + true_x[2];
   out_7889067351301155348[3] = -nom_x[3] + true_x[3];
   out_7889067351301155348[4] = -nom_x[4] + true_x[4];
   out_7889067351301155348[5] = -nom_x[5] + true_x[5];
   out_7889067351301155348[6] = -nom_x[6] + true_x[6];
   out_7889067351301155348[7] = -nom_x[7] + true_x[7];
   out_7889067351301155348[8] = -nom_x[8] + true_x[8];
   out_7889067351301155348[9] = -nom_x[9] + true_x[9];
   out_7889067351301155348[10] = -nom_x[10] + true_x[10];
   out_7889067351301155348[11] = -nom_x[11] + true_x[11];
   out_7889067351301155348[12] = -nom_x[12] + true_x[12];
   out_7889067351301155348[13] = -nom_x[13] + true_x[13];
   out_7889067351301155348[14] = -nom_x[14] + true_x[14];
   out_7889067351301155348[15] = -nom_x[15] + true_x[15];
   out_7889067351301155348[16] = -nom_x[16] + true_x[16];
   out_7889067351301155348[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4540834082394384415) {
   out_4540834082394384415[0] = 1.0;
   out_4540834082394384415[1] = 0.0;
   out_4540834082394384415[2] = 0.0;
   out_4540834082394384415[3] = 0.0;
   out_4540834082394384415[4] = 0.0;
   out_4540834082394384415[5] = 0.0;
   out_4540834082394384415[6] = 0.0;
   out_4540834082394384415[7] = 0.0;
   out_4540834082394384415[8] = 0.0;
   out_4540834082394384415[9] = 0.0;
   out_4540834082394384415[10] = 0.0;
   out_4540834082394384415[11] = 0.0;
   out_4540834082394384415[12] = 0.0;
   out_4540834082394384415[13] = 0.0;
   out_4540834082394384415[14] = 0.0;
   out_4540834082394384415[15] = 0.0;
   out_4540834082394384415[16] = 0.0;
   out_4540834082394384415[17] = 0.0;
   out_4540834082394384415[18] = 0.0;
   out_4540834082394384415[19] = 1.0;
   out_4540834082394384415[20] = 0.0;
   out_4540834082394384415[21] = 0.0;
   out_4540834082394384415[22] = 0.0;
   out_4540834082394384415[23] = 0.0;
   out_4540834082394384415[24] = 0.0;
   out_4540834082394384415[25] = 0.0;
   out_4540834082394384415[26] = 0.0;
   out_4540834082394384415[27] = 0.0;
   out_4540834082394384415[28] = 0.0;
   out_4540834082394384415[29] = 0.0;
   out_4540834082394384415[30] = 0.0;
   out_4540834082394384415[31] = 0.0;
   out_4540834082394384415[32] = 0.0;
   out_4540834082394384415[33] = 0.0;
   out_4540834082394384415[34] = 0.0;
   out_4540834082394384415[35] = 0.0;
   out_4540834082394384415[36] = 0.0;
   out_4540834082394384415[37] = 0.0;
   out_4540834082394384415[38] = 1.0;
   out_4540834082394384415[39] = 0.0;
   out_4540834082394384415[40] = 0.0;
   out_4540834082394384415[41] = 0.0;
   out_4540834082394384415[42] = 0.0;
   out_4540834082394384415[43] = 0.0;
   out_4540834082394384415[44] = 0.0;
   out_4540834082394384415[45] = 0.0;
   out_4540834082394384415[46] = 0.0;
   out_4540834082394384415[47] = 0.0;
   out_4540834082394384415[48] = 0.0;
   out_4540834082394384415[49] = 0.0;
   out_4540834082394384415[50] = 0.0;
   out_4540834082394384415[51] = 0.0;
   out_4540834082394384415[52] = 0.0;
   out_4540834082394384415[53] = 0.0;
   out_4540834082394384415[54] = 0.0;
   out_4540834082394384415[55] = 0.0;
   out_4540834082394384415[56] = 0.0;
   out_4540834082394384415[57] = 1.0;
   out_4540834082394384415[58] = 0.0;
   out_4540834082394384415[59] = 0.0;
   out_4540834082394384415[60] = 0.0;
   out_4540834082394384415[61] = 0.0;
   out_4540834082394384415[62] = 0.0;
   out_4540834082394384415[63] = 0.0;
   out_4540834082394384415[64] = 0.0;
   out_4540834082394384415[65] = 0.0;
   out_4540834082394384415[66] = 0.0;
   out_4540834082394384415[67] = 0.0;
   out_4540834082394384415[68] = 0.0;
   out_4540834082394384415[69] = 0.0;
   out_4540834082394384415[70] = 0.0;
   out_4540834082394384415[71] = 0.0;
   out_4540834082394384415[72] = 0.0;
   out_4540834082394384415[73] = 0.0;
   out_4540834082394384415[74] = 0.0;
   out_4540834082394384415[75] = 0.0;
   out_4540834082394384415[76] = 1.0;
   out_4540834082394384415[77] = 0.0;
   out_4540834082394384415[78] = 0.0;
   out_4540834082394384415[79] = 0.0;
   out_4540834082394384415[80] = 0.0;
   out_4540834082394384415[81] = 0.0;
   out_4540834082394384415[82] = 0.0;
   out_4540834082394384415[83] = 0.0;
   out_4540834082394384415[84] = 0.0;
   out_4540834082394384415[85] = 0.0;
   out_4540834082394384415[86] = 0.0;
   out_4540834082394384415[87] = 0.0;
   out_4540834082394384415[88] = 0.0;
   out_4540834082394384415[89] = 0.0;
   out_4540834082394384415[90] = 0.0;
   out_4540834082394384415[91] = 0.0;
   out_4540834082394384415[92] = 0.0;
   out_4540834082394384415[93] = 0.0;
   out_4540834082394384415[94] = 0.0;
   out_4540834082394384415[95] = 1.0;
   out_4540834082394384415[96] = 0.0;
   out_4540834082394384415[97] = 0.0;
   out_4540834082394384415[98] = 0.0;
   out_4540834082394384415[99] = 0.0;
   out_4540834082394384415[100] = 0.0;
   out_4540834082394384415[101] = 0.0;
   out_4540834082394384415[102] = 0.0;
   out_4540834082394384415[103] = 0.0;
   out_4540834082394384415[104] = 0.0;
   out_4540834082394384415[105] = 0.0;
   out_4540834082394384415[106] = 0.0;
   out_4540834082394384415[107] = 0.0;
   out_4540834082394384415[108] = 0.0;
   out_4540834082394384415[109] = 0.0;
   out_4540834082394384415[110] = 0.0;
   out_4540834082394384415[111] = 0.0;
   out_4540834082394384415[112] = 0.0;
   out_4540834082394384415[113] = 0.0;
   out_4540834082394384415[114] = 1.0;
   out_4540834082394384415[115] = 0.0;
   out_4540834082394384415[116] = 0.0;
   out_4540834082394384415[117] = 0.0;
   out_4540834082394384415[118] = 0.0;
   out_4540834082394384415[119] = 0.0;
   out_4540834082394384415[120] = 0.0;
   out_4540834082394384415[121] = 0.0;
   out_4540834082394384415[122] = 0.0;
   out_4540834082394384415[123] = 0.0;
   out_4540834082394384415[124] = 0.0;
   out_4540834082394384415[125] = 0.0;
   out_4540834082394384415[126] = 0.0;
   out_4540834082394384415[127] = 0.0;
   out_4540834082394384415[128] = 0.0;
   out_4540834082394384415[129] = 0.0;
   out_4540834082394384415[130] = 0.0;
   out_4540834082394384415[131] = 0.0;
   out_4540834082394384415[132] = 0.0;
   out_4540834082394384415[133] = 1.0;
   out_4540834082394384415[134] = 0.0;
   out_4540834082394384415[135] = 0.0;
   out_4540834082394384415[136] = 0.0;
   out_4540834082394384415[137] = 0.0;
   out_4540834082394384415[138] = 0.0;
   out_4540834082394384415[139] = 0.0;
   out_4540834082394384415[140] = 0.0;
   out_4540834082394384415[141] = 0.0;
   out_4540834082394384415[142] = 0.0;
   out_4540834082394384415[143] = 0.0;
   out_4540834082394384415[144] = 0.0;
   out_4540834082394384415[145] = 0.0;
   out_4540834082394384415[146] = 0.0;
   out_4540834082394384415[147] = 0.0;
   out_4540834082394384415[148] = 0.0;
   out_4540834082394384415[149] = 0.0;
   out_4540834082394384415[150] = 0.0;
   out_4540834082394384415[151] = 0.0;
   out_4540834082394384415[152] = 1.0;
   out_4540834082394384415[153] = 0.0;
   out_4540834082394384415[154] = 0.0;
   out_4540834082394384415[155] = 0.0;
   out_4540834082394384415[156] = 0.0;
   out_4540834082394384415[157] = 0.0;
   out_4540834082394384415[158] = 0.0;
   out_4540834082394384415[159] = 0.0;
   out_4540834082394384415[160] = 0.0;
   out_4540834082394384415[161] = 0.0;
   out_4540834082394384415[162] = 0.0;
   out_4540834082394384415[163] = 0.0;
   out_4540834082394384415[164] = 0.0;
   out_4540834082394384415[165] = 0.0;
   out_4540834082394384415[166] = 0.0;
   out_4540834082394384415[167] = 0.0;
   out_4540834082394384415[168] = 0.0;
   out_4540834082394384415[169] = 0.0;
   out_4540834082394384415[170] = 0.0;
   out_4540834082394384415[171] = 1.0;
   out_4540834082394384415[172] = 0.0;
   out_4540834082394384415[173] = 0.0;
   out_4540834082394384415[174] = 0.0;
   out_4540834082394384415[175] = 0.0;
   out_4540834082394384415[176] = 0.0;
   out_4540834082394384415[177] = 0.0;
   out_4540834082394384415[178] = 0.0;
   out_4540834082394384415[179] = 0.0;
   out_4540834082394384415[180] = 0.0;
   out_4540834082394384415[181] = 0.0;
   out_4540834082394384415[182] = 0.0;
   out_4540834082394384415[183] = 0.0;
   out_4540834082394384415[184] = 0.0;
   out_4540834082394384415[185] = 0.0;
   out_4540834082394384415[186] = 0.0;
   out_4540834082394384415[187] = 0.0;
   out_4540834082394384415[188] = 0.0;
   out_4540834082394384415[189] = 0.0;
   out_4540834082394384415[190] = 1.0;
   out_4540834082394384415[191] = 0.0;
   out_4540834082394384415[192] = 0.0;
   out_4540834082394384415[193] = 0.0;
   out_4540834082394384415[194] = 0.0;
   out_4540834082394384415[195] = 0.0;
   out_4540834082394384415[196] = 0.0;
   out_4540834082394384415[197] = 0.0;
   out_4540834082394384415[198] = 0.0;
   out_4540834082394384415[199] = 0.0;
   out_4540834082394384415[200] = 0.0;
   out_4540834082394384415[201] = 0.0;
   out_4540834082394384415[202] = 0.0;
   out_4540834082394384415[203] = 0.0;
   out_4540834082394384415[204] = 0.0;
   out_4540834082394384415[205] = 0.0;
   out_4540834082394384415[206] = 0.0;
   out_4540834082394384415[207] = 0.0;
   out_4540834082394384415[208] = 0.0;
   out_4540834082394384415[209] = 1.0;
   out_4540834082394384415[210] = 0.0;
   out_4540834082394384415[211] = 0.0;
   out_4540834082394384415[212] = 0.0;
   out_4540834082394384415[213] = 0.0;
   out_4540834082394384415[214] = 0.0;
   out_4540834082394384415[215] = 0.0;
   out_4540834082394384415[216] = 0.0;
   out_4540834082394384415[217] = 0.0;
   out_4540834082394384415[218] = 0.0;
   out_4540834082394384415[219] = 0.0;
   out_4540834082394384415[220] = 0.0;
   out_4540834082394384415[221] = 0.0;
   out_4540834082394384415[222] = 0.0;
   out_4540834082394384415[223] = 0.0;
   out_4540834082394384415[224] = 0.0;
   out_4540834082394384415[225] = 0.0;
   out_4540834082394384415[226] = 0.0;
   out_4540834082394384415[227] = 0.0;
   out_4540834082394384415[228] = 1.0;
   out_4540834082394384415[229] = 0.0;
   out_4540834082394384415[230] = 0.0;
   out_4540834082394384415[231] = 0.0;
   out_4540834082394384415[232] = 0.0;
   out_4540834082394384415[233] = 0.0;
   out_4540834082394384415[234] = 0.0;
   out_4540834082394384415[235] = 0.0;
   out_4540834082394384415[236] = 0.0;
   out_4540834082394384415[237] = 0.0;
   out_4540834082394384415[238] = 0.0;
   out_4540834082394384415[239] = 0.0;
   out_4540834082394384415[240] = 0.0;
   out_4540834082394384415[241] = 0.0;
   out_4540834082394384415[242] = 0.0;
   out_4540834082394384415[243] = 0.0;
   out_4540834082394384415[244] = 0.0;
   out_4540834082394384415[245] = 0.0;
   out_4540834082394384415[246] = 0.0;
   out_4540834082394384415[247] = 1.0;
   out_4540834082394384415[248] = 0.0;
   out_4540834082394384415[249] = 0.0;
   out_4540834082394384415[250] = 0.0;
   out_4540834082394384415[251] = 0.0;
   out_4540834082394384415[252] = 0.0;
   out_4540834082394384415[253] = 0.0;
   out_4540834082394384415[254] = 0.0;
   out_4540834082394384415[255] = 0.0;
   out_4540834082394384415[256] = 0.0;
   out_4540834082394384415[257] = 0.0;
   out_4540834082394384415[258] = 0.0;
   out_4540834082394384415[259] = 0.0;
   out_4540834082394384415[260] = 0.0;
   out_4540834082394384415[261] = 0.0;
   out_4540834082394384415[262] = 0.0;
   out_4540834082394384415[263] = 0.0;
   out_4540834082394384415[264] = 0.0;
   out_4540834082394384415[265] = 0.0;
   out_4540834082394384415[266] = 1.0;
   out_4540834082394384415[267] = 0.0;
   out_4540834082394384415[268] = 0.0;
   out_4540834082394384415[269] = 0.0;
   out_4540834082394384415[270] = 0.0;
   out_4540834082394384415[271] = 0.0;
   out_4540834082394384415[272] = 0.0;
   out_4540834082394384415[273] = 0.0;
   out_4540834082394384415[274] = 0.0;
   out_4540834082394384415[275] = 0.0;
   out_4540834082394384415[276] = 0.0;
   out_4540834082394384415[277] = 0.0;
   out_4540834082394384415[278] = 0.0;
   out_4540834082394384415[279] = 0.0;
   out_4540834082394384415[280] = 0.0;
   out_4540834082394384415[281] = 0.0;
   out_4540834082394384415[282] = 0.0;
   out_4540834082394384415[283] = 0.0;
   out_4540834082394384415[284] = 0.0;
   out_4540834082394384415[285] = 1.0;
   out_4540834082394384415[286] = 0.0;
   out_4540834082394384415[287] = 0.0;
   out_4540834082394384415[288] = 0.0;
   out_4540834082394384415[289] = 0.0;
   out_4540834082394384415[290] = 0.0;
   out_4540834082394384415[291] = 0.0;
   out_4540834082394384415[292] = 0.0;
   out_4540834082394384415[293] = 0.0;
   out_4540834082394384415[294] = 0.0;
   out_4540834082394384415[295] = 0.0;
   out_4540834082394384415[296] = 0.0;
   out_4540834082394384415[297] = 0.0;
   out_4540834082394384415[298] = 0.0;
   out_4540834082394384415[299] = 0.0;
   out_4540834082394384415[300] = 0.0;
   out_4540834082394384415[301] = 0.0;
   out_4540834082394384415[302] = 0.0;
   out_4540834082394384415[303] = 0.0;
   out_4540834082394384415[304] = 1.0;
   out_4540834082394384415[305] = 0.0;
   out_4540834082394384415[306] = 0.0;
   out_4540834082394384415[307] = 0.0;
   out_4540834082394384415[308] = 0.0;
   out_4540834082394384415[309] = 0.0;
   out_4540834082394384415[310] = 0.0;
   out_4540834082394384415[311] = 0.0;
   out_4540834082394384415[312] = 0.0;
   out_4540834082394384415[313] = 0.0;
   out_4540834082394384415[314] = 0.0;
   out_4540834082394384415[315] = 0.0;
   out_4540834082394384415[316] = 0.0;
   out_4540834082394384415[317] = 0.0;
   out_4540834082394384415[318] = 0.0;
   out_4540834082394384415[319] = 0.0;
   out_4540834082394384415[320] = 0.0;
   out_4540834082394384415[321] = 0.0;
   out_4540834082394384415[322] = 0.0;
   out_4540834082394384415[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5838883875807084413) {
   out_5838883875807084413[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5838883875807084413[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5838883875807084413[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5838883875807084413[3] = dt*state[12] + state[3];
   out_5838883875807084413[4] = dt*state[13] + state[4];
   out_5838883875807084413[5] = dt*state[14] + state[5];
   out_5838883875807084413[6] = state[6];
   out_5838883875807084413[7] = state[7];
   out_5838883875807084413[8] = state[8];
   out_5838883875807084413[9] = state[9];
   out_5838883875807084413[10] = state[10];
   out_5838883875807084413[11] = state[11];
   out_5838883875807084413[12] = state[12];
   out_5838883875807084413[13] = state[13];
   out_5838883875807084413[14] = state[14];
   out_5838883875807084413[15] = state[15];
   out_5838883875807084413[16] = state[16];
   out_5838883875807084413[17] = state[17];
}
void F_fun(double *state, double dt, double *out_109845279864739526) {
   out_109845279864739526[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_109845279864739526[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_109845279864739526[2] = 0;
   out_109845279864739526[3] = 0;
   out_109845279864739526[4] = 0;
   out_109845279864739526[5] = 0;
   out_109845279864739526[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_109845279864739526[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_109845279864739526[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_109845279864739526[9] = 0;
   out_109845279864739526[10] = 0;
   out_109845279864739526[11] = 0;
   out_109845279864739526[12] = 0;
   out_109845279864739526[13] = 0;
   out_109845279864739526[14] = 0;
   out_109845279864739526[15] = 0;
   out_109845279864739526[16] = 0;
   out_109845279864739526[17] = 0;
   out_109845279864739526[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_109845279864739526[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_109845279864739526[20] = 0;
   out_109845279864739526[21] = 0;
   out_109845279864739526[22] = 0;
   out_109845279864739526[23] = 0;
   out_109845279864739526[24] = 0;
   out_109845279864739526[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_109845279864739526[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_109845279864739526[27] = 0;
   out_109845279864739526[28] = 0;
   out_109845279864739526[29] = 0;
   out_109845279864739526[30] = 0;
   out_109845279864739526[31] = 0;
   out_109845279864739526[32] = 0;
   out_109845279864739526[33] = 0;
   out_109845279864739526[34] = 0;
   out_109845279864739526[35] = 0;
   out_109845279864739526[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_109845279864739526[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_109845279864739526[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_109845279864739526[39] = 0;
   out_109845279864739526[40] = 0;
   out_109845279864739526[41] = 0;
   out_109845279864739526[42] = 0;
   out_109845279864739526[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_109845279864739526[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_109845279864739526[45] = 0;
   out_109845279864739526[46] = 0;
   out_109845279864739526[47] = 0;
   out_109845279864739526[48] = 0;
   out_109845279864739526[49] = 0;
   out_109845279864739526[50] = 0;
   out_109845279864739526[51] = 0;
   out_109845279864739526[52] = 0;
   out_109845279864739526[53] = 0;
   out_109845279864739526[54] = 0;
   out_109845279864739526[55] = 0;
   out_109845279864739526[56] = 0;
   out_109845279864739526[57] = 1;
   out_109845279864739526[58] = 0;
   out_109845279864739526[59] = 0;
   out_109845279864739526[60] = 0;
   out_109845279864739526[61] = 0;
   out_109845279864739526[62] = 0;
   out_109845279864739526[63] = 0;
   out_109845279864739526[64] = 0;
   out_109845279864739526[65] = 0;
   out_109845279864739526[66] = dt;
   out_109845279864739526[67] = 0;
   out_109845279864739526[68] = 0;
   out_109845279864739526[69] = 0;
   out_109845279864739526[70] = 0;
   out_109845279864739526[71] = 0;
   out_109845279864739526[72] = 0;
   out_109845279864739526[73] = 0;
   out_109845279864739526[74] = 0;
   out_109845279864739526[75] = 0;
   out_109845279864739526[76] = 1;
   out_109845279864739526[77] = 0;
   out_109845279864739526[78] = 0;
   out_109845279864739526[79] = 0;
   out_109845279864739526[80] = 0;
   out_109845279864739526[81] = 0;
   out_109845279864739526[82] = 0;
   out_109845279864739526[83] = 0;
   out_109845279864739526[84] = 0;
   out_109845279864739526[85] = dt;
   out_109845279864739526[86] = 0;
   out_109845279864739526[87] = 0;
   out_109845279864739526[88] = 0;
   out_109845279864739526[89] = 0;
   out_109845279864739526[90] = 0;
   out_109845279864739526[91] = 0;
   out_109845279864739526[92] = 0;
   out_109845279864739526[93] = 0;
   out_109845279864739526[94] = 0;
   out_109845279864739526[95] = 1;
   out_109845279864739526[96] = 0;
   out_109845279864739526[97] = 0;
   out_109845279864739526[98] = 0;
   out_109845279864739526[99] = 0;
   out_109845279864739526[100] = 0;
   out_109845279864739526[101] = 0;
   out_109845279864739526[102] = 0;
   out_109845279864739526[103] = 0;
   out_109845279864739526[104] = dt;
   out_109845279864739526[105] = 0;
   out_109845279864739526[106] = 0;
   out_109845279864739526[107] = 0;
   out_109845279864739526[108] = 0;
   out_109845279864739526[109] = 0;
   out_109845279864739526[110] = 0;
   out_109845279864739526[111] = 0;
   out_109845279864739526[112] = 0;
   out_109845279864739526[113] = 0;
   out_109845279864739526[114] = 1;
   out_109845279864739526[115] = 0;
   out_109845279864739526[116] = 0;
   out_109845279864739526[117] = 0;
   out_109845279864739526[118] = 0;
   out_109845279864739526[119] = 0;
   out_109845279864739526[120] = 0;
   out_109845279864739526[121] = 0;
   out_109845279864739526[122] = 0;
   out_109845279864739526[123] = 0;
   out_109845279864739526[124] = 0;
   out_109845279864739526[125] = 0;
   out_109845279864739526[126] = 0;
   out_109845279864739526[127] = 0;
   out_109845279864739526[128] = 0;
   out_109845279864739526[129] = 0;
   out_109845279864739526[130] = 0;
   out_109845279864739526[131] = 0;
   out_109845279864739526[132] = 0;
   out_109845279864739526[133] = 1;
   out_109845279864739526[134] = 0;
   out_109845279864739526[135] = 0;
   out_109845279864739526[136] = 0;
   out_109845279864739526[137] = 0;
   out_109845279864739526[138] = 0;
   out_109845279864739526[139] = 0;
   out_109845279864739526[140] = 0;
   out_109845279864739526[141] = 0;
   out_109845279864739526[142] = 0;
   out_109845279864739526[143] = 0;
   out_109845279864739526[144] = 0;
   out_109845279864739526[145] = 0;
   out_109845279864739526[146] = 0;
   out_109845279864739526[147] = 0;
   out_109845279864739526[148] = 0;
   out_109845279864739526[149] = 0;
   out_109845279864739526[150] = 0;
   out_109845279864739526[151] = 0;
   out_109845279864739526[152] = 1;
   out_109845279864739526[153] = 0;
   out_109845279864739526[154] = 0;
   out_109845279864739526[155] = 0;
   out_109845279864739526[156] = 0;
   out_109845279864739526[157] = 0;
   out_109845279864739526[158] = 0;
   out_109845279864739526[159] = 0;
   out_109845279864739526[160] = 0;
   out_109845279864739526[161] = 0;
   out_109845279864739526[162] = 0;
   out_109845279864739526[163] = 0;
   out_109845279864739526[164] = 0;
   out_109845279864739526[165] = 0;
   out_109845279864739526[166] = 0;
   out_109845279864739526[167] = 0;
   out_109845279864739526[168] = 0;
   out_109845279864739526[169] = 0;
   out_109845279864739526[170] = 0;
   out_109845279864739526[171] = 1;
   out_109845279864739526[172] = 0;
   out_109845279864739526[173] = 0;
   out_109845279864739526[174] = 0;
   out_109845279864739526[175] = 0;
   out_109845279864739526[176] = 0;
   out_109845279864739526[177] = 0;
   out_109845279864739526[178] = 0;
   out_109845279864739526[179] = 0;
   out_109845279864739526[180] = 0;
   out_109845279864739526[181] = 0;
   out_109845279864739526[182] = 0;
   out_109845279864739526[183] = 0;
   out_109845279864739526[184] = 0;
   out_109845279864739526[185] = 0;
   out_109845279864739526[186] = 0;
   out_109845279864739526[187] = 0;
   out_109845279864739526[188] = 0;
   out_109845279864739526[189] = 0;
   out_109845279864739526[190] = 1;
   out_109845279864739526[191] = 0;
   out_109845279864739526[192] = 0;
   out_109845279864739526[193] = 0;
   out_109845279864739526[194] = 0;
   out_109845279864739526[195] = 0;
   out_109845279864739526[196] = 0;
   out_109845279864739526[197] = 0;
   out_109845279864739526[198] = 0;
   out_109845279864739526[199] = 0;
   out_109845279864739526[200] = 0;
   out_109845279864739526[201] = 0;
   out_109845279864739526[202] = 0;
   out_109845279864739526[203] = 0;
   out_109845279864739526[204] = 0;
   out_109845279864739526[205] = 0;
   out_109845279864739526[206] = 0;
   out_109845279864739526[207] = 0;
   out_109845279864739526[208] = 0;
   out_109845279864739526[209] = 1;
   out_109845279864739526[210] = 0;
   out_109845279864739526[211] = 0;
   out_109845279864739526[212] = 0;
   out_109845279864739526[213] = 0;
   out_109845279864739526[214] = 0;
   out_109845279864739526[215] = 0;
   out_109845279864739526[216] = 0;
   out_109845279864739526[217] = 0;
   out_109845279864739526[218] = 0;
   out_109845279864739526[219] = 0;
   out_109845279864739526[220] = 0;
   out_109845279864739526[221] = 0;
   out_109845279864739526[222] = 0;
   out_109845279864739526[223] = 0;
   out_109845279864739526[224] = 0;
   out_109845279864739526[225] = 0;
   out_109845279864739526[226] = 0;
   out_109845279864739526[227] = 0;
   out_109845279864739526[228] = 1;
   out_109845279864739526[229] = 0;
   out_109845279864739526[230] = 0;
   out_109845279864739526[231] = 0;
   out_109845279864739526[232] = 0;
   out_109845279864739526[233] = 0;
   out_109845279864739526[234] = 0;
   out_109845279864739526[235] = 0;
   out_109845279864739526[236] = 0;
   out_109845279864739526[237] = 0;
   out_109845279864739526[238] = 0;
   out_109845279864739526[239] = 0;
   out_109845279864739526[240] = 0;
   out_109845279864739526[241] = 0;
   out_109845279864739526[242] = 0;
   out_109845279864739526[243] = 0;
   out_109845279864739526[244] = 0;
   out_109845279864739526[245] = 0;
   out_109845279864739526[246] = 0;
   out_109845279864739526[247] = 1;
   out_109845279864739526[248] = 0;
   out_109845279864739526[249] = 0;
   out_109845279864739526[250] = 0;
   out_109845279864739526[251] = 0;
   out_109845279864739526[252] = 0;
   out_109845279864739526[253] = 0;
   out_109845279864739526[254] = 0;
   out_109845279864739526[255] = 0;
   out_109845279864739526[256] = 0;
   out_109845279864739526[257] = 0;
   out_109845279864739526[258] = 0;
   out_109845279864739526[259] = 0;
   out_109845279864739526[260] = 0;
   out_109845279864739526[261] = 0;
   out_109845279864739526[262] = 0;
   out_109845279864739526[263] = 0;
   out_109845279864739526[264] = 0;
   out_109845279864739526[265] = 0;
   out_109845279864739526[266] = 1;
   out_109845279864739526[267] = 0;
   out_109845279864739526[268] = 0;
   out_109845279864739526[269] = 0;
   out_109845279864739526[270] = 0;
   out_109845279864739526[271] = 0;
   out_109845279864739526[272] = 0;
   out_109845279864739526[273] = 0;
   out_109845279864739526[274] = 0;
   out_109845279864739526[275] = 0;
   out_109845279864739526[276] = 0;
   out_109845279864739526[277] = 0;
   out_109845279864739526[278] = 0;
   out_109845279864739526[279] = 0;
   out_109845279864739526[280] = 0;
   out_109845279864739526[281] = 0;
   out_109845279864739526[282] = 0;
   out_109845279864739526[283] = 0;
   out_109845279864739526[284] = 0;
   out_109845279864739526[285] = 1;
   out_109845279864739526[286] = 0;
   out_109845279864739526[287] = 0;
   out_109845279864739526[288] = 0;
   out_109845279864739526[289] = 0;
   out_109845279864739526[290] = 0;
   out_109845279864739526[291] = 0;
   out_109845279864739526[292] = 0;
   out_109845279864739526[293] = 0;
   out_109845279864739526[294] = 0;
   out_109845279864739526[295] = 0;
   out_109845279864739526[296] = 0;
   out_109845279864739526[297] = 0;
   out_109845279864739526[298] = 0;
   out_109845279864739526[299] = 0;
   out_109845279864739526[300] = 0;
   out_109845279864739526[301] = 0;
   out_109845279864739526[302] = 0;
   out_109845279864739526[303] = 0;
   out_109845279864739526[304] = 1;
   out_109845279864739526[305] = 0;
   out_109845279864739526[306] = 0;
   out_109845279864739526[307] = 0;
   out_109845279864739526[308] = 0;
   out_109845279864739526[309] = 0;
   out_109845279864739526[310] = 0;
   out_109845279864739526[311] = 0;
   out_109845279864739526[312] = 0;
   out_109845279864739526[313] = 0;
   out_109845279864739526[314] = 0;
   out_109845279864739526[315] = 0;
   out_109845279864739526[316] = 0;
   out_109845279864739526[317] = 0;
   out_109845279864739526[318] = 0;
   out_109845279864739526[319] = 0;
   out_109845279864739526[320] = 0;
   out_109845279864739526[321] = 0;
   out_109845279864739526[322] = 0;
   out_109845279864739526[323] = 1;
}
void h_4(double *state, double *unused, double *out_7376796496379396405) {
   out_7376796496379396405[0] = state[6] + state[9];
   out_7376796496379396405[1] = state[7] + state[10];
   out_7376796496379396405[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5738781564277282519) {
   out_5738781564277282519[0] = 0;
   out_5738781564277282519[1] = 0;
   out_5738781564277282519[2] = 0;
   out_5738781564277282519[3] = 0;
   out_5738781564277282519[4] = 0;
   out_5738781564277282519[5] = 0;
   out_5738781564277282519[6] = 1;
   out_5738781564277282519[7] = 0;
   out_5738781564277282519[8] = 0;
   out_5738781564277282519[9] = 1;
   out_5738781564277282519[10] = 0;
   out_5738781564277282519[11] = 0;
   out_5738781564277282519[12] = 0;
   out_5738781564277282519[13] = 0;
   out_5738781564277282519[14] = 0;
   out_5738781564277282519[15] = 0;
   out_5738781564277282519[16] = 0;
   out_5738781564277282519[17] = 0;
   out_5738781564277282519[18] = 0;
   out_5738781564277282519[19] = 0;
   out_5738781564277282519[20] = 0;
   out_5738781564277282519[21] = 0;
   out_5738781564277282519[22] = 0;
   out_5738781564277282519[23] = 0;
   out_5738781564277282519[24] = 0;
   out_5738781564277282519[25] = 1;
   out_5738781564277282519[26] = 0;
   out_5738781564277282519[27] = 0;
   out_5738781564277282519[28] = 1;
   out_5738781564277282519[29] = 0;
   out_5738781564277282519[30] = 0;
   out_5738781564277282519[31] = 0;
   out_5738781564277282519[32] = 0;
   out_5738781564277282519[33] = 0;
   out_5738781564277282519[34] = 0;
   out_5738781564277282519[35] = 0;
   out_5738781564277282519[36] = 0;
   out_5738781564277282519[37] = 0;
   out_5738781564277282519[38] = 0;
   out_5738781564277282519[39] = 0;
   out_5738781564277282519[40] = 0;
   out_5738781564277282519[41] = 0;
   out_5738781564277282519[42] = 0;
   out_5738781564277282519[43] = 0;
   out_5738781564277282519[44] = 1;
   out_5738781564277282519[45] = 0;
   out_5738781564277282519[46] = 0;
   out_5738781564277282519[47] = 1;
   out_5738781564277282519[48] = 0;
   out_5738781564277282519[49] = 0;
   out_5738781564277282519[50] = 0;
   out_5738781564277282519[51] = 0;
   out_5738781564277282519[52] = 0;
   out_5738781564277282519[53] = 0;
}
void h_10(double *state, double *unused, double *out_6055011749097057420) {
   out_6055011749097057420[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6055011749097057420[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6055011749097057420[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_577215189563252109) {
   out_577215189563252109[0] = 0;
   out_577215189563252109[1] = 9.8100000000000005*cos(state[1]);
   out_577215189563252109[2] = 0;
   out_577215189563252109[3] = 0;
   out_577215189563252109[4] = -state[8];
   out_577215189563252109[5] = state[7];
   out_577215189563252109[6] = 0;
   out_577215189563252109[7] = state[5];
   out_577215189563252109[8] = -state[4];
   out_577215189563252109[9] = 0;
   out_577215189563252109[10] = 0;
   out_577215189563252109[11] = 0;
   out_577215189563252109[12] = 1;
   out_577215189563252109[13] = 0;
   out_577215189563252109[14] = 0;
   out_577215189563252109[15] = 1;
   out_577215189563252109[16] = 0;
   out_577215189563252109[17] = 0;
   out_577215189563252109[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_577215189563252109[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_577215189563252109[20] = 0;
   out_577215189563252109[21] = state[8];
   out_577215189563252109[22] = 0;
   out_577215189563252109[23] = -state[6];
   out_577215189563252109[24] = -state[5];
   out_577215189563252109[25] = 0;
   out_577215189563252109[26] = state[3];
   out_577215189563252109[27] = 0;
   out_577215189563252109[28] = 0;
   out_577215189563252109[29] = 0;
   out_577215189563252109[30] = 0;
   out_577215189563252109[31] = 1;
   out_577215189563252109[32] = 0;
   out_577215189563252109[33] = 0;
   out_577215189563252109[34] = 1;
   out_577215189563252109[35] = 0;
   out_577215189563252109[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_577215189563252109[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_577215189563252109[38] = 0;
   out_577215189563252109[39] = -state[7];
   out_577215189563252109[40] = state[6];
   out_577215189563252109[41] = 0;
   out_577215189563252109[42] = state[4];
   out_577215189563252109[43] = -state[3];
   out_577215189563252109[44] = 0;
   out_577215189563252109[45] = 0;
   out_577215189563252109[46] = 0;
   out_577215189563252109[47] = 0;
   out_577215189563252109[48] = 0;
   out_577215189563252109[49] = 0;
   out_577215189563252109[50] = 1;
   out_577215189563252109[51] = 0;
   out_577215189563252109[52] = 0;
   out_577215189563252109[53] = 1;
}
void h_13(double *state, double *unused, double *out_5427081213082996441) {
   out_5427081213082996441[0] = state[3];
   out_5427081213082996441[1] = state[4];
   out_5427081213082996441[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1905026100974758495) {
   out_1905026100974758495[0] = 0;
   out_1905026100974758495[1] = 0;
   out_1905026100974758495[2] = 0;
   out_1905026100974758495[3] = 1;
   out_1905026100974758495[4] = 0;
   out_1905026100974758495[5] = 0;
   out_1905026100974758495[6] = 0;
   out_1905026100974758495[7] = 0;
   out_1905026100974758495[8] = 0;
   out_1905026100974758495[9] = 0;
   out_1905026100974758495[10] = 0;
   out_1905026100974758495[11] = 0;
   out_1905026100974758495[12] = 0;
   out_1905026100974758495[13] = 0;
   out_1905026100974758495[14] = 0;
   out_1905026100974758495[15] = 0;
   out_1905026100974758495[16] = 0;
   out_1905026100974758495[17] = 0;
   out_1905026100974758495[18] = 0;
   out_1905026100974758495[19] = 0;
   out_1905026100974758495[20] = 0;
   out_1905026100974758495[21] = 0;
   out_1905026100974758495[22] = 1;
   out_1905026100974758495[23] = 0;
   out_1905026100974758495[24] = 0;
   out_1905026100974758495[25] = 0;
   out_1905026100974758495[26] = 0;
   out_1905026100974758495[27] = 0;
   out_1905026100974758495[28] = 0;
   out_1905026100974758495[29] = 0;
   out_1905026100974758495[30] = 0;
   out_1905026100974758495[31] = 0;
   out_1905026100974758495[32] = 0;
   out_1905026100974758495[33] = 0;
   out_1905026100974758495[34] = 0;
   out_1905026100974758495[35] = 0;
   out_1905026100974758495[36] = 0;
   out_1905026100974758495[37] = 0;
   out_1905026100974758495[38] = 0;
   out_1905026100974758495[39] = 0;
   out_1905026100974758495[40] = 0;
   out_1905026100974758495[41] = 1;
   out_1905026100974758495[42] = 0;
   out_1905026100974758495[43] = 0;
   out_1905026100974758495[44] = 0;
   out_1905026100974758495[45] = 0;
   out_1905026100974758495[46] = 0;
   out_1905026100974758495[47] = 0;
   out_1905026100974758495[48] = 0;
   out_1905026100974758495[49] = 0;
   out_1905026100974758495[50] = 0;
   out_1905026100974758495[51] = 0;
   out_1905026100974758495[52] = 0;
   out_1905026100974758495[53] = 0;
}
void h_14(double *state, double *unused, double *out_8789398688358496903) {
   out_8789398688358496903[0] = state[6];
   out_8789398688358496903[1] = state[7];
   out_8789398688358496903[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2655993131981910223) {
   out_2655993131981910223[0] = 0;
   out_2655993131981910223[1] = 0;
   out_2655993131981910223[2] = 0;
   out_2655993131981910223[3] = 0;
   out_2655993131981910223[4] = 0;
   out_2655993131981910223[5] = 0;
   out_2655993131981910223[6] = 1;
   out_2655993131981910223[7] = 0;
   out_2655993131981910223[8] = 0;
   out_2655993131981910223[9] = 0;
   out_2655993131981910223[10] = 0;
   out_2655993131981910223[11] = 0;
   out_2655993131981910223[12] = 0;
   out_2655993131981910223[13] = 0;
   out_2655993131981910223[14] = 0;
   out_2655993131981910223[15] = 0;
   out_2655993131981910223[16] = 0;
   out_2655993131981910223[17] = 0;
   out_2655993131981910223[18] = 0;
   out_2655993131981910223[19] = 0;
   out_2655993131981910223[20] = 0;
   out_2655993131981910223[21] = 0;
   out_2655993131981910223[22] = 0;
   out_2655993131981910223[23] = 0;
   out_2655993131981910223[24] = 0;
   out_2655993131981910223[25] = 1;
   out_2655993131981910223[26] = 0;
   out_2655993131981910223[27] = 0;
   out_2655993131981910223[28] = 0;
   out_2655993131981910223[29] = 0;
   out_2655993131981910223[30] = 0;
   out_2655993131981910223[31] = 0;
   out_2655993131981910223[32] = 0;
   out_2655993131981910223[33] = 0;
   out_2655993131981910223[34] = 0;
   out_2655993131981910223[35] = 0;
   out_2655993131981910223[36] = 0;
   out_2655993131981910223[37] = 0;
   out_2655993131981910223[38] = 0;
   out_2655993131981910223[39] = 0;
   out_2655993131981910223[40] = 0;
   out_2655993131981910223[41] = 0;
   out_2655993131981910223[42] = 0;
   out_2655993131981910223[43] = 0;
   out_2655993131981910223[44] = 1;
   out_2655993131981910223[45] = 0;
   out_2655993131981910223[46] = 0;
   out_2655993131981910223[47] = 0;
   out_2655993131981910223[48] = 0;
   out_2655993131981910223[49] = 0;
   out_2655993131981910223[50] = 0;
   out_2655993131981910223[51] = 0;
   out_2655993131981910223[52] = 0;
   out_2655993131981910223[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_342512457886391952) {
  err_fun(nom_x, delta_x, out_342512457886391952);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7889067351301155348) {
  inv_err_fun(nom_x, true_x, out_7889067351301155348);
}
void pose_H_mod_fun(double *state, double *out_4540834082394384415) {
  H_mod_fun(state, out_4540834082394384415);
}
void pose_f_fun(double *state, double dt, double *out_5838883875807084413) {
  f_fun(state,  dt, out_5838883875807084413);
}
void pose_F_fun(double *state, double dt, double *out_109845279864739526) {
  F_fun(state,  dt, out_109845279864739526);
}
void pose_h_4(double *state, double *unused, double *out_7376796496379396405) {
  h_4(state, unused, out_7376796496379396405);
}
void pose_H_4(double *state, double *unused, double *out_5738781564277282519) {
  H_4(state, unused, out_5738781564277282519);
}
void pose_h_10(double *state, double *unused, double *out_6055011749097057420) {
  h_10(state, unused, out_6055011749097057420);
}
void pose_H_10(double *state, double *unused, double *out_577215189563252109) {
  H_10(state, unused, out_577215189563252109);
}
void pose_h_13(double *state, double *unused, double *out_5427081213082996441) {
  h_13(state, unused, out_5427081213082996441);
}
void pose_H_13(double *state, double *unused, double *out_1905026100974758495) {
  H_13(state, unused, out_1905026100974758495);
}
void pose_h_14(double *state, double *unused, double *out_8789398688358496903) {
  h_14(state, unused, out_8789398688358496903);
}
void pose_H_14(double *state, double *unused, double *out_2655993131981910223) {
  H_14(state, unused, out_2655993131981910223);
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
