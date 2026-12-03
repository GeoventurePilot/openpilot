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
void err_fun(double *nom_x, double *delta_x, double *out_3282907155992254369) {
   out_3282907155992254369[0] = delta_x[0] + nom_x[0];
   out_3282907155992254369[1] = delta_x[1] + nom_x[1];
   out_3282907155992254369[2] = delta_x[2] + nom_x[2];
   out_3282907155992254369[3] = delta_x[3] + nom_x[3];
   out_3282907155992254369[4] = delta_x[4] + nom_x[4];
   out_3282907155992254369[5] = delta_x[5] + nom_x[5];
   out_3282907155992254369[6] = delta_x[6] + nom_x[6];
   out_3282907155992254369[7] = delta_x[7] + nom_x[7];
   out_3282907155992254369[8] = delta_x[8] + nom_x[8];
   out_3282907155992254369[9] = delta_x[9] + nom_x[9];
   out_3282907155992254369[10] = delta_x[10] + nom_x[10];
   out_3282907155992254369[11] = delta_x[11] + nom_x[11];
   out_3282907155992254369[12] = delta_x[12] + nom_x[12];
   out_3282907155992254369[13] = delta_x[13] + nom_x[13];
   out_3282907155992254369[14] = delta_x[14] + nom_x[14];
   out_3282907155992254369[15] = delta_x[15] + nom_x[15];
   out_3282907155992254369[16] = delta_x[16] + nom_x[16];
   out_3282907155992254369[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8007440566164598863) {
   out_8007440566164598863[0] = -nom_x[0] + true_x[0];
   out_8007440566164598863[1] = -nom_x[1] + true_x[1];
   out_8007440566164598863[2] = -nom_x[2] + true_x[2];
   out_8007440566164598863[3] = -nom_x[3] + true_x[3];
   out_8007440566164598863[4] = -nom_x[4] + true_x[4];
   out_8007440566164598863[5] = -nom_x[5] + true_x[5];
   out_8007440566164598863[6] = -nom_x[6] + true_x[6];
   out_8007440566164598863[7] = -nom_x[7] + true_x[7];
   out_8007440566164598863[8] = -nom_x[8] + true_x[8];
   out_8007440566164598863[9] = -nom_x[9] + true_x[9];
   out_8007440566164598863[10] = -nom_x[10] + true_x[10];
   out_8007440566164598863[11] = -nom_x[11] + true_x[11];
   out_8007440566164598863[12] = -nom_x[12] + true_x[12];
   out_8007440566164598863[13] = -nom_x[13] + true_x[13];
   out_8007440566164598863[14] = -nom_x[14] + true_x[14];
   out_8007440566164598863[15] = -nom_x[15] + true_x[15];
   out_8007440566164598863[16] = -nom_x[16] + true_x[16];
   out_8007440566164598863[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6653561039186937468) {
   out_6653561039186937468[0] = 1.0;
   out_6653561039186937468[1] = 0.0;
   out_6653561039186937468[2] = 0.0;
   out_6653561039186937468[3] = 0.0;
   out_6653561039186937468[4] = 0.0;
   out_6653561039186937468[5] = 0.0;
   out_6653561039186937468[6] = 0.0;
   out_6653561039186937468[7] = 0.0;
   out_6653561039186937468[8] = 0.0;
   out_6653561039186937468[9] = 0.0;
   out_6653561039186937468[10] = 0.0;
   out_6653561039186937468[11] = 0.0;
   out_6653561039186937468[12] = 0.0;
   out_6653561039186937468[13] = 0.0;
   out_6653561039186937468[14] = 0.0;
   out_6653561039186937468[15] = 0.0;
   out_6653561039186937468[16] = 0.0;
   out_6653561039186937468[17] = 0.0;
   out_6653561039186937468[18] = 0.0;
   out_6653561039186937468[19] = 1.0;
   out_6653561039186937468[20] = 0.0;
   out_6653561039186937468[21] = 0.0;
   out_6653561039186937468[22] = 0.0;
   out_6653561039186937468[23] = 0.0;
   out_6653561039186937468[24] = 0.0;
   out_6653561039186937468[25] = 0.0;
   out_6653561039186937468[26] = 0.0;
   out_6653561039186937468[27] = 0.0;
   out_6653561039186937468[28] = 0.0;
   out_6653561039186937468[29] = 0.0;
   out_6653561039186937468[30] = 0.0;
   out_6653561039186937468[31] = 0.0;
   out_6653561039186937468[32] = 0.0;
   out_6653561039186937468[33] = 0.0;
   out_6653561039186937468[34] = 0.0;
   out_6653561039186937468[35] = 0.0;
   out_6653561039186937468[36] = 0.0;
   out_6653561039186937468[37] = 0.0;
   out_6653561039186937468[38] = 1.0;
   out_6653561039186937468[39] = 0.0;
   out_6653561039186937468[40] = 0.0;
   out_6653561039186937468[41] = 0.0;
   out_6653561039186937468[42] = 0.0;
   out_6653561039186937468[43] = 0.0;
   out_6653561039186937468[44] = 0.0;
   out_6653561039186937468[45] = 0.0;
   out_6653561039186937468[46] = 0.0;
   out_6653561039186937468[47] = 0.0;
   out_6653561039186937468[48] = 0.0;
   out_6653561039186937468[49] = 0.0;
   out_6653561039186937468[50] = 0.0;
   out_6653561039186937468[51] = 0.0;
   out_6653561039186937468[52] = 0.0;
   out_6653561039186937468[53] = 0.0;
   out_6653561039186937468[54] = 0.0;
   out_6653561039186937468[55] = 0.0;
   out_6653561039186937468[56] = 0.0;
   out_6653561039186937468[57] = 1.0;
   out_6653561039186937468[58] = 0.0;
   out_6653561039186937468[59] = 0.0;
   out_6653561039186937468[60] = 0.0;
   out_6653561039186937468[61] = 0.0;
   out_6653561039186937468[62] = 0.0;
   out_6653561039186937468[63] = 0.0;
   out_6653561039186937468[64] = 0.0;
   out_6653561039186937468[65] = 0.0;
   out_6653561039186937468[66] = 0.0;
   out_6653561039186937468[67] = 0.0;
   out_6653561039186937468[68] = 0.0;
   out_6653561039186937468[69] = 0.0;
   out_6653561039186937468[70] = 0.0;
   out_6653561039186937468[71] = 0.0;
   out_6653561039186937468[72] = 0.0;
   out_6653561039186937468[73] = 0.0;
   out_6653561039186937468[74] = 0.0;
   out_6653561039186937468[75] = 0.0;
   out_6653561039186937468[76] = 1.0;
   out_6653561039186937468[77] = 0.0;
   out_6653561039186937468[78] = 0.0;
   out_6653561039186937468[79] = 0.0;
   out_6653561039186937468[80] = 0.0;
   out_6653561039186937468[81] = 0.0;
   out_6653561039186937468[82] = 0.0;
   out_6653561039186937468[83] = 0.0;
   out_6653561039186937468[84] = 0.0;
   out_6653561039186937468[85] = 0.0;
   out_6653561039186937468[86] = 0.0;
   out_6653561039186937468[87] = 0.0;
   out_6653561039186937468[88] = 0.0;
   out_6653561039186937468[89] = 0.0;
   out_6653561039186937468[90] = 0.0;
   out_6653561039186937468[91] = 0.0;
   out_6653561039186937468[92] = 0.0;
   out_6653561039186937468[93] = 0.0;
   out_6653561039186937468[94] = 0.0;
   out_6653561039186937468[95] = 1.0;
   out_6653561039186937468[96] = 0.0;
   out_6653561039186937468[97] = 0.0;
   out_6653561039186937468[98] = 0.0;
   out_6653561039186937468[99] = 0.0;
   out_6653561039186937468[100] = 0.0;
   out_6653561039186937468[101] = 0.0;
   out_6653561039186937468[102] = 0.0;
   out_6653561039186937468[103] = 0.0;
   out_6653561039186937468[104] = 0.0;
   out_6653561039186937468[105] = 0.0;
   out_6653561039186937468[106] = 0.0;
   out_6653561039186937468[107] = 0.0;
   out_6653561039186937468[108] = 0.0;
   out_6653561039186937468[109] = 0.0;
   out_6653561039186937468[110] = 0.0;
   out_6653561039186937468[111] = 0.0;
   out_6653561039186937468[112] = 0.0;
   out_6653561039186937468[113] = 0.0;
   out_6653561039186937468[114] = 1.0;
   out_6653561039186937468[115] = 0.0;
   out_6653561039186937468[116] = 0.0;
   out_6653561039186937468[117] = 0.0;
   out_6653561039186937468[118] = 0.0;
   out_6653561039186937468[119] = 0.0;
   out_6653561039186937468[120] = 0.0;
   out_6653561039186937468[121] = 0.0;
   out_6653561039186937468[122] = 0.0;
   out_6653561039186937468[123] = 0.0;
   out_6653561039186937468[124] = 0.0;
   out_6653561039186937468[125] = 0.0;
   out_6653561039186937468[126] = 0.0;
   out_6653561039186937468[127] = 0.0;
   out_6653561039186937468[128] = 0.0;
   out_6653561039186937468[129] = 0.0;
   out_6653561039186937468[130] = 0.0;
   out_6653561039186937468[131] = 0.0;
   out_6653561039186937468[132] = 0.0;
   out_6653561039186937468[133] = 1.0;
   out_6653561039186937468[134] = 0.0;
   out_6653561039186937468[135] = 0.0;
   out_6653561039186937468[136] = 0.0;
   out_6653561039186937468[137] = 0.0;
   out_6653561039186937468[138] = 0.0;
   out_6653561039186937468[139] = 0.0;
   out_6653561039186937468[140] = 0.0;
   out_6653561039186937468[141] = 0.0;
   out_6653561039186937468[142] = 0.0;
   out_6653561039186937468[143] = 0.0;
   out_6653561039186937468[144] = 0.0;
   out_6653561039186937468[145] = 0.0;
   out_6653561039186937468[146] = 0.0;
   out_6653561039186937468[147] = 0.0;
   out_6653561039186937468[148] = 0.0;
   out_6653561039186937468[149] = 0.0;
   out_6653561039186937468[150] = 0.0;
   out_6653561039186937468[151] = 0.0;
   out_6653561039186937468[152] = 1.0;
   out_6653561039186937468[153] = 0.0;
   out_6653561039186937468[154] = 0.0;
   out_6653561039186937468[155] = 0.0;
   out_6653561039186937468[156] = 0.0;
   out_6653561039186937468[157] = 0.0;
   out_6653561039186937468[158] = 0.0;
   out_6653561039186937468[159] = 0.0;
   out_6653561039186937468[160] = 0.0;
   out_6653561039186937468[161] = 0.0;
   out_6653561039186937468[162] = 0.0;
   out_6653561039186937468[163] = 0.0;
   out_6653561039186937468[164] = 0.0;
   out_6653561039186937468[165] = 0.0;
   out_6653561039186937468[166] = 0.0;
   out_6653561039186937468[167] = 0.0;
   out_6653561039186937468[168] = 0.0;
   out_6653561039186937468[169] = 0.0;
   out_6653561039186937468[170] = 0.0;
   out_6653561039186937468[171] = 1.0;
   out_6653561039186937468[172] = 0.0;
   out_6653561039186937468[173] = 0.0;
   out_6653561039186937468[174] = 0.0;
   out_6653561039186937468[175] = 0.0;
   out_6653561039186937468[176] = 0.0;
   out_6653561039186937468[177] = 0.0;
   out_6653561039186937468[178] = 0.0;
   out_6653561039186937468[179] = 0.0;
   out_6653561039186937468[180] = 0.0;
   out_6653561039186937468[181] = 0.0;
   out_6653561039186937468[182] = 0.0;
   out_6653561039186937468[183] = 0.0;
   out_6653561039186937468[184] = 0.0;
   out_6653561039186937468[185] = 0.0;
   out_6653561039186937468[186] = 0.0;
   out_6653561039186937468[187] = 0.0;
   out_6653561039186937468[188] = 0.0;
   out_6653561039186937468[189] = 0.0;
   out_6653561039186937468[190] = 1.0;
   out_6653561039186937468[191] = 0.0;
   out_6653561039186937468[192] = 0.0;
   out_6653561039186937468[193] = 0.0;
   out_6653561039186937468[194] = 0.0;
   out_6653561039186937468[195] = 0.0;
   out_6653561039186937468[196] = 0.0;
   out_6653561039186937468[197] = 0.0;
   out_6653561039186937468[198] = 0.0;
   out_6653561039186937468[199] = 0.0;
   out_6653561039186937468[200] = 0.0;
   out_6653561039186937468[201] = 0.0;
   out_6653561039186937468[202] = 0.0;
   out_6653561039186937468[203] = 0.0;
   out_6653561039186937468[204] = 0.0;
   out_6653561039186937468[205] = 0.0;
   out_6653561039186937468[206] = 0.0;
   out_6653561039186937468[207] = 0.0;
   out_6653561039186937468[208] = 0.0;
   out_6653561039186937468[209] = 1.0;
   out_6653561039186937468[210] = 0.0;
   out_6653561039186937468[211] = 0.0;
   out_6653561039186937468[212] = 0.0;
   out_6653561039186937468[213] = 0.0;
   out_6653561039186937468[214] = 0.0;
   out_6653561039186937468[215] = 0.0;
   out_6653561039186937468[216] = 0.0;
   out_6653561039186937468[217] = 0.0;
   out_6653561039186937468[218] = 0.0;
   out_6653561039186937468[219] = 0.0;
   out_6653561039186937468[220] = 0.0;
   out_6653561039186937468[221] = 0.0;
   out_6653561039186937468[222] = 0.0;
   out_6653561039186937468[223] = 0.0;
   out_6653561039186937468[224] = 0.0;
   out_6653561039186937468[225] = 0.0;
   out_6653561039186937468[226] = 0.0;
   out_6653561039186937468[227] = 0.0;
   out_6653561039186937468[228] = 1.0;
   out_6653561039186937468[229] = 0.0;
   out_6653561039186937468[230] = 0.0;
   out_6653561039186937468[231] = 0.0;
   out_6653561039186937468[232] = 0.0;
   out_6653561039186937468[233] = 0.0;
   out_6653561039186937468[234] = 0.0;
   out_6653561039186937468[235] = 0.0;
   out_6653561039186937468[236] = 0.0;
   out_6653561039186937468[237] = 0.0;
   out_6653561039186937468[238] = 0.0;
   out_6653561039186937468[239] = 0.0;
   out_6653561039186937468[240] = 0.0;
   out_6653561039186937468[241] = 0.0;
   out_6653561039186937468[242] = 0.0;
   out_6653561039186937468[243] = 0.0;
   out_6653561039186937468[244] = 0.0;
   out_6653561039186937468[245] = 0.0;
   out_6653561039186937468[246] = 0.0;
   out_6653561039186937468[247] = 1.0;
   out_6653561039186937468[248] = 0.0;
   out_6653561039186937468[249] = 0.0;
   out_6653561039186937468[250] = 0.0;
   out_6653561039186937468[251] = 0.0;
   out_6653561039186937468[252] = 0.0;
   out_6653561039186937468[253] = 0.0;
   out_6653561039186937468[254] = 0.0;
   out_6653561039186937468[255] = 0.0;
   out_6653561039186937468[256] = 0.0;
   out_6653561039186937468[257] = 0.0;
   out_6653561039186937468[258] = 0.0;
   out_6653561039186937468[259] = 0.0;
   out_6653561039186937468[260] = 0.0;
   out_6653561039186937468[261] = 0.0;
   out_6653561039186937468[262] = 0.0;
   out_6653561039186937468[263] = 0.0;
   out_6653561039186937468[264] = 0.0;
   out_6653561039186937468[265] = 0.0;
   out_6653561039186937468[266] = 1.0;
   out_6653561039186937468[267] = 0.0;
   out_6653561039186937468[268] = 0.0;
   out_6653561039186937468[269] = 0.0;
   out_6653561039186937468[270] = 0.0;
   out_6653561039186937468[271] = 0.0;
   out_6653561039186937468[272] = 0.0;
   out_6653561039186937468[273] = 0.0;
   out_6653561039186937468[274] = 0.0;
   out_6653561039186937468[275] = 0.0;
   out_6653561039186937468[276] = 0.0;
   out_6653561039186937468[277] = 0.0;
   out_6653561039186937468[278] = 0.0;
   out_6653561039186937468[279] = 0.0;
   out_6653561039186937468[280] = 0.0;
   out_6653561039186937468[281] = 0.0;
   out_6653561039186937468[282] = 0.0;
   out_6653561039186937468[283] = 0.0;
   out_6653561039186937468[284] = 0.0;
   out_6653561039186937468[285] = 1.0;
   out_6653561039186937468[286] = 0.0;
   out_6653561039186937468[287] = 0.0;
   out_6653561039186937468[288] = 0.0;
   out_6653561039186937468[289] = 0.0;
   out_6653561039186937468[290] = 0.0;
   out_6653561039186937468[291] = 0.0;
   out_6653561039186937468[292] = 0.0;
   out_6653561039186937468[293] = 0.0;
   out_6653561039186937468[294] = 0.0;
   out_6653561039186937468[295] = 0.0;
   out_6653561039186937468[296] = 0.0;
   out_6653561039186937468[297] = 0.0;
   out_6653561039186937468[298] = 0.0;
   out_6653561039186937468[299] = 0.0;
   out_6653561039186937468[300] = 0.0;
   out_6653561039186937468[301] = 0.0;
   out_6653561039186937468[302] = 0.0;
   out_6653561039186937468[303] = 0.0;
   out_6653561039186937468[304] = 1.0;
   out_6653561039186937468[305] = 0.0;
   out_6653561039186937468[306] = 0.0;
   out_6653561039186937468[307] = 0.0;
   out_6653561039186937468[308] = 0.0;
   out_6653561039186937468[309] = 0.0;
   out_6653561039186937468[310] = 0.0;
   out_6653561039186937468[311] = 0.0;
   out_6653561039186937468[312] = 0.0;
   out_6653561039186937468[313] = 0.0;
   out_6653561039186937468[314] = 0.0;
   out_6653561039186937468[315] = 0.0;
   out_6653561039186937468[316] = 0.0;
   out_6653561039186937468[317] = 0.0;
   out_6653561039186937468[318] = 0.0;
   out_6653561039186937468[319] = 0.0;
   out_6653561039186937468[320] = 0.0;
   out_6653561039186937468[321] = 0.0;
   out_6653561039186937468[322] = 0.0;
   out_6653561039186937468[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7651126153720938308) {
   out_7651126153720938308[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7651126153720938308[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7651126153720938308[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7651126153720938308[3] = dt*state[12] + state[3];
   out_7651126153720938308[4] = dt*state[13] + state[4];
   out_7651126153720938308[5] = dt*state[14] + state[5];
   out_7651126153720938308[6] = state[6];
   out_7651126153720938308[7] = state[7];
   out_7651126153720938308[8] = state[8];
   out_7651126153720938308[9] = state[9];
   out_7651126153720938308[10] = state[10];
   out_7651126153720938308[11] = state[11];
   out_7651126153720938308[12] = state[12];
   out_7651126153720938308[13] = state[13];
   out_7651126153720938308[14] = state[14];
   out_7651126153720938308[15] = state[15];
   out_7651126153720938308[16] = state[16];
   out_7651126153720938308[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7692481927695124218) {
   out_7692481927695124218[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7692481927695124218[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7692481927695124218[2] = 0;
   out_7692481927695124218[3] = 0;
   out_7692481927695124218[4] = 0;
   out_7692481927695124218[5] = 0;
   out_7692481927695124218[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7692481927695124218[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7692481927695124218[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7692481927695124218[9] = 0;
   out_7692481927695124218[10] = 0;
   out_7692481927695124218[11] = 0;
   out_7692481927695124218[12] = 0;
   out_7692481927695124218[13] = 0;
   out_7692481927695124218[14] = 0;
   out_7692481927695124218[15] = 0;
   out_7692481927695124218[16] = 0;
   out_7692481927695124218[17] = 0;
   out_7692481927695124218[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7692481927695124218[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7692481927695124218[20] = 0;
   out_7692481927695124218[21] = 0;
   out_7692481927695124218[22] = 0;
   out_7692481927695124218[23] = 0;
   out_7692481927695124218[24] = 0;
   out_7692481927695124218[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7692481927695124218[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7692481927695124218[27] = 0;
   out_7692481927695124218[28] = 0;
   out_7692481927695124218[29] = 0;
   out_7692481927695124218[30] = 0;
   out_7692481927695124218[31] = 0;
   out_7692481927695124218[32] = 0;
   out_7692481927695124218[33] = 0;
   out_7692481927695124218[34] = 0;
   out_7692481927695124218[35] = 0;
   out_7692481927695124218[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7692481927695124218[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7692481927695124218[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7692481927695124218[39] = 0;
   out_7692481927695124218[40] = 0;
   out_7692481927695124218[41] = 0;
   out_7692481927695124218[42] = 0;
   out_7692481927695124218[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7692481927695124218[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7692481927695124218[45] = 0;
   out_7692481927695124218[46] = 0;
   out_7692481927695124218[47] = 0;
   out_7692481927695124218[48] = 0;
   out_7692481927695124218[49] = 0;
   out_7692481927695124218[50] = 0;
   out_7692481927695124218[51] = 0;
   out_7692481927695124218[52] = 0;
   out_7692481927695124218[53] = 0;
   out_7692481927695124218[54] = 0;
   out_7692481927695124218[55] = 0;
   out_7692481927695124218[56] = 0;
   out_7692481927695124218[57] = 1;
   out_7692481927695124218[58] = 0;
   out_7692481927695124218[59] = 0;
   out_7692481927695124218[60] = 0;
   out_7692481927695124218[61] = 0;
   out_7692481927695124218[62] = 0;
   out_7692481927695124218[63] = 0;
   out_7692481927695124218[64] = 0;
   out_7692481927695124218[65] = 0;
   out_7692481927695124218[66] = dt;
   out_7692481927695124218[67] = 0;
   out_7692481927695124218[68] = 0;
   out_7692481927695124218[69] = 0;
   out_7692481927695124218[70] = 0;
   out_7692481927695124218[71] = 0;
   out_7692481927695124218[72] = 0;
   out_7692481927695124218[73] = 0;
   out_7692481927695124218[74] = 0;
   out_7692481927695124218[75] = 0;
   out_7692481927695124218[76] = 1;
   out_7692481927695124218[77] = 0;
   out_7692481927695124218[78] = 0;
   out_7692481927695124218[79] = 0;
   out_7692481927695124218[80] = 0;
   out_7692481927695124218[81] = 0;
   out_7692481927695124218[82] = 0;
   out_7692481927695124218[83] = 0;
   out_7692481927695124218[84] = 0;
   out_7692481927695124218[85] = dt;
   out_7692481927695124218[86] = 0;
   out_7692481927695124218[87] = 0;
   out_7692481927695124218[88] = 0;
   out_7692481927695124218[89] = 0;
   out_7692481927695124218[90] = 0;
   out_7692481927695124218[91] = 0;
   out_7692481927695124218[92] = 0;
   out_7692481927695124218[93] = 0;
   out_7692481927695124218[94] = 0;
   out_7692481927695124218[95] = 1;
   out_7692481927695124218[96] = 0;
   out_7692481927695124218[97] = 0;
   out_7692481927695124218[98] = 0;
   out_7692481927695124218[99] = 0;
   out_7692481927695124218[100] = 0;
   out_7692481927695124218[101] = 0;
   out_7692481927695124218[102] = 0;
   out_7692481927695124218[103] = 0;
   out_7692481927695124218[104] = dt;
   out_7692481927695124218[105] = 0;
   out_7692481927695124218[106] = 0;
   out_7692481927695124218[107] = 0;
   out_7692481927695124218[108] = 0;
   out_7692481927695124218[109] = 0;
   out_7692481927695124218[110] = 0;
   out_7692481927695124218[111] = 0;
   out_7692481927695124218[112] = 0;
   out_7692481927695124218[113] = 0;
   out_7692481927695124218[114] = 1;
   out_7692481927695124218[115] = 0;
   out_7692481927695124218[116] = 0;
   out_7692481927695124218[117] = 0;
   out_7692481927695124218[118] = 0;
   out_7692481927695124218[119] = 0;
   out_7692481927695124218[120] = 0;
   out_7692481927695124218[121] = 0;
   out_7692481927695124218[122] = 0;
   out_7692481927695124218[123] = 0;
   out_7692481927695124218[124] = 0;
   out_7692481927695124218[125] = 0;
   out_7692481927695124218[126] = 0;
   out_7692481927695124218[127] = 0;
   out_7692481927695124218[128] = 0;
   out_7692481927695124218[129] = 0;
   out_7692481927695124218[130] = 0;
   out_7692481927695124218[131] = 0;
   out_7692481927695124218[132] = 0;
   out_7692481927695124218[133] = 1;
   out_7692481927695124218[134] = 0;
   out_7692481927695124218[135] = 0;
   out_7692481927695124218[136] = 0;
   out_7692481927695124218[137] = 0;
   out_7692481927695124218[138] = 0;
   out_7692481927695124218[139] = 0;
   out_7692481927695124218[140] = 0;
   out_7692481927695124218[141] = 0;
   out_7692481927695124218[142] = 0;
   out_7692481927695124218[143] = 0;
   out_7692481927695124218[144] = 0;
   out_7692481927695124218[145] = 0;
   out_7692481927695124218[146] = 0;
   out_7692481927695124218[147] = 0;
   out_7692481927695124218[148] = 0;
   out_7692481927695124218[149] = 0;
   out_7692481927695124218[150] = 0;
   out_7692481927695124218[151] = 0;
   out_7692481927695124218[152] = 1;
   out_7692481927695124218[153] = 0;
   out_7692481927695124218[154] = 0;
   out_7692481927695124218[155] = 0;
   out_7692481927695124218[156] = 0;
   out_7692481927695124218[157] = 0;
   out_7692481927695124218[158] = 0;
   out_7692481927695124218[159] = 0;
   out_7692481927695124218[160] = 0;
   out_7692481927695124218[161] = 0;
   out_7692481927695124218[162] = 0;
   out_7692481927695124218[163] = 0;
   out_7692481927695124218[164] = 0;
   out_7692481927695124218[165] = 0;
   out_7692481927695124218[166] = 0;
   out_7692481927695124218[167] = 0;
   out_7692481927695124218[168] = 0;
   out_7692481927695124218[169] = 0;
   out_7692481927695124218[170] = 0;
   out_7692481927695124218[171] = 1;
   out_7692481927695124218[172] = 0;
   out_7692481927695124218[173] = 0;
   out_7692481927695124218[174] = 0;
   out_7692481927695124218[175] = 0;
   out_7692481927695124218[176] = 0;
   out_7692481927695124218[177] = 0;
   out_7692481927695124218[178] = 0;
   out_7692481927695124218[179] = 0;
   out_7692481927695124218[180] = 0;
   out_7692481927695124218[181] = 0;
   out_7692481927695124218[182] = 0;
   out_7692481927695124218[183] = 0;
   out_7692481927695124218[184] = 0;
   out_7692481927695124218[185] = 0;
   out_7692481927695124218[186] = 0;
   out_7692481927695124218[187] = 0;
   out_7692481927695124218[188] = 0;
   out_7692481927695124218[189] = 0;
   out_7692481927695124218[190] = 1;
   out_7692481927695124218[191] = 0;
   out_7692481927695124218[192] = 0;
   out_7692481927695124218[193] = 0;
   out_7692481927695124218[194] = 0;
   out_7692481927695124218[195] = 0;
   out_7692481927695124218[196] = 0;
   out_7692481927695124218[197] = 0;
   out_7692481927695124218[198] = 0;
   out_7692481927695124218[199] = 0;
   out_7692481927695124218[200] = 0;
   out_7692481927695124218[201] = 0;
   out_7692481927695124218[202] = 0;
   out_7692481927695124218[203] = 0;
   out_7692481927695124218[204] = 0;
   out_7692481927695124218[205] = 0;
   out_7692481927695124218[206] = 0;
   out_7692481927695124218[207] = 0;
   out_7692481927695124218[208] = 0;
   out_7692481927695124218[209] = 1;
   out_7692481927695124218[210] = 0;
   out_7692481927695124218[211] = 0;
   out_7692481927695124218[212] = 0;
   out_7692481927695124218[213] = 0;
   out_7692481927695124218[214] = 0;
   out_7692481927695124218[215] = 0;
   out_7692481927695124218[216] = 0;
   out_7692481927695124218[217] = 0;
   out_7692481927695124218[218] = 0;
   out_7692481927695124218[219] = 0;
   out_7692481927695124218[220] = 0;
   out_7692481927695124218[221] = 0;
   out_7692481927695124218[222] = 0;
   out_7692481927695124218[223] = 0;
   out_7692481927695124218[224] = 0;
   out_7692481927695124218[225] = 0;
   out_7692481927695124218[226] = 0;
   out_7692481927695124218[227] = 0;
   out_7692481927695124218[228] = 1;
   out_7692481927695124218[229] = 0;
   out_7692481927695124218[230] = 0;
   out_7692481927695124218[231] = 0;
   out_7692481927695124218[232] = 0;
   out_7692481927695124218[233] = 0;
   out_7692481927695124218[234] = 0;
   out_7692481927695124218[235] = 0;
   out_7692481927695124218[236] = 0;
   out_7692481927695124218[237] = 0;
   out_7692481927695124218[238] = 0;
   out_7692481927695124218[239] = 0;
   out_7692481927695124218[240] = 0;
   out_7692481927695124218[241] = 0;
   out_7692481927695124218[242] = 0;
   out_7692481927695124218[243] = 0;
   out_7692481927695124218[244] = 0;
   out_7692481927695124218[245] = 0;
   out_7692481927695124218[246] = 0;
   out_7692481927695124218[247] = 1;
   out_7692481927695124218[248] = 0;
   out_7692481927695124218[249] = 0;
   out_7692481927695124218[250] = 0;
   out_7692481927695124218[251] = 0;
   out_7692481927695124218[252] = 0;
   out_7692481927695124218[253] = 0;
   out_7692481927695124218[254] = 0;
   out_7692481927695124218[255] = 0;
   out_7692481927695124218[256] = 0;
   out_7692481927695124218[257] = 0;
   out_7692481927695124218[258] = 0;
   out_7692481927695124218[259] = 0;
   out_7692481927695124218[260] = 0;
   out_7692481927695124218[261] = 0;
   out_7692481927695124218[262] = 0;
   out_7692481927695124218[263] = 0;
   out_7692481927695124218[264] = 0;
   out_7692481927695124218[265] = 0;
   out_7692481927695124218[266] = 1;
   out_7692481927695124218[267] = 0;
   out_7692481927695124218[268] = 0;
   out_7692481927695124218[269] = 0;
   out_7692481927695124218[270] = 0;
   out_7692481927695124218[271] = 0;
   out_7692481927695124218[272] = 0;
   out_7692481927695124218[273] = 0;
   out_7692481927695124218[274] = 0;
   out_7692481927695124218[275] = 0;
   out_7692481927695124218[276] = 0;
   out_7692481927695124218[277] = 0;
   out_7692481927695124218[278] = 0;
   out_7692481927695124218[279] = 0;
   out_7692481927695124218[280] = 0;
   out_7692481927695124218[281] = 0;
   out_7692481927695124218[282] = 0;
   out_7692481927695124218[283] = 0;
   out_7692481927695124218[284] = 0;
   out_7692481927695124218[285] = 1;
   out_7692481927695124218[286] = 0;
   out_7692481927695124218[287] = 0;
   out_7692481927695124218[288] = 0;
   out_7692481927695124218[289] = 0;
   out_7692481927695124218[290] = 0;
   out_7692481927695124218[291] = 0;
   out_7692481927695124218[292] = 0;
   out_7692481927695124218[293] = 0;
   out_7692481927695124218[294] = 0;
   out_7692481927695124218[295] = 0;
   out_7692481927695124218[296] = 0;
   out_7692481927695124218[297] = 0;
   out_7692481927695124218[298] = 0;
   out_7692481927695124218[299] = 0;
   out_7692481927695124218[300] = 0;
   out_7692481927695124218[301] = 0;
   out_7692481927695124218[302] = 0;
   out_7692481927695124218[303] = 0;
   out_7692481927695124218[304] = 1;
   out_7692481927695124218[305] = 0;
   out_7692481927695124218[306] = 0;
   out_7692481927695124218[307] = 0;
   out_7692481927695124218[308] = 0;
   out_7692481927695124218[309] = 0;
   out_7692481927695124218[310] = 0;
   out_7692481927695124218[311] = 0;
   out_7692481927695124218[312] = 0;
   out_7692481927695124218[313] = 0;
   out_7692481927695124218[314] = 0;
   out_7692481927695124218[315] = 0;
   out_7692481927695124218[316] = 0;
   out_7692481927695124218[317] = 0;
   out_7692481927695124218[318] = 0;
   out_7692481927695124218[319] = 0;
   out_7692481927695124218[320] = 0;
   out_7692481927695124218[321] = 0;
   out_7692481927695124218[322] = 0;
   out_7692481927695124218[323] = 1;
}
void h_4(double *state, double *unused, double *out_5432669855650340103) {
   out_5432669855650340103[0] = state[6] + state[9];
   out_5432669855650340103[1] = state[7] + state[10];
   out_5432669855650340103[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8518960955731664895) {
   out_8518960955731664895[0] = 0;
   out_8518960955731664895[1] = 0;
   out_8518960955731664895[2] = 0;
   out_8518960955731664895[3] = 0;
   out_8518960955731664895[4] = 0;
   out_8518960955731664895[5] = 0;
   out_8518960955731664895[6] = 1;
   out_8518960955731664895[7] = 0;
   out_8518960955731664895[8] = 0;
   out_8518960955731664895[9] = 1;
   out_8518960955731664895[10] = 0;
   out_8518960955731664895[11] = 0;
   out_8518960955731664895[12] = 0;
   out_8518960955731664895[13] = 0;
   out_8518960955731664895[14] = 0;
   out_8518960955731664895[15] = 0;
   out_8518960955731664895[16] = 0;
   out_8518960955731664895[17] = 0;
   out_8518960955731664895[18] = 0;
   out_8518960955731664895[19] = 0;
   out_8518960955731664895[20] = 0;
   out_8518960955731664895[21] = 0;
   out_8518960955731664895[22] = 0;
   out_8518960955731664895[23] = 0;
   out_8518960955731664895[24] = 0;
   out_8518960955731664895[25] = 1;
   out_8518960955731664895[26] = 0;
   out_8518960955731664895[27] = 0;
   out_8518960955731664895[28] = 1;
   out_8518960955731664895[29] = 0;
   out_8518960955731664895[30] = 0;
   out_8518960955731664895[31] = 0;
   out_8518960955731664895[32] = 0;
   out_8518960955731664895[33] = 0;
   out_8518960955731664895[34] = 0;
   out_8518960955731664895[35] = 0;
   out_8518960955731664895[36] = 0;
   out_8518960955731664895[37] = 0;
   out_8518960955731664895[38] = 0;
   out_8518960955731664895[39] = 0;
   out_8518960955731664895[40] = 0;
   out_8518960955731664895[41] = 0;
   out_8518960955731664895[42] = 0;
   out_8518960955731664895[43] = 0;
   out_8518960955731664895[44] = 1;
   out_8518960955731664895[45] = 0;
   out_8518960955731664895[46] = 0;
   out_8518960955731664895[47] = 1;
   out_8518960955731664895[48] = 0;
   out_8518960955731664895[49] = 0;
   out_8518960955731664895[50] = 0;
   out_8518960955731664895[51] = 0;
   out_8518960955731664895[52] = 0;
   out_8518960955731664895[53] = 0;
}
void h_10(double *state, double *unused, double *out_6652263043467040843) {
   out_6652263043467040843[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6652263043467040843[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6652263043467040843[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7376277586348497689) {
   out_7376277586348497689[0] = 0;
   out_7376277586348497689[1] = 9.8100000000000005*cos(state[1]);
   out_7376277586348497689[2] = 0;
   out_7376277586348497689[3] = 0;
   out_7376277586348497689[4] = -state[8];
   out_7376277586348497689[5] = state[7];
   out_7376277586348497689[6] = 0;
   out_7376277586348497689[7] = state[5];
   out_7376277586348497689[8] = -state[4];
   out_7376277586348497689[9] = 0;
   out_7376277586348497689[10] = 0;
   out_7376277586348497689[11] = 0;
   out_7376277586348497689[12] = 1;
   out_7376277586348497689[13] = 0;
   out_7376277586348497689[14] = 0;
   out_7376277586348497689[15] = 1;
   out_7376277586348497689[16] = 0;
   out_7376277586348497689[17] = 0;
   out_7376277586348497689[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7376277586348497689[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7376277586348497689[20] = 0;
   out_7376277586348497689[21] = state[8];
   out_7376277586348497689[22] = 0;
   out_7376277586348497689[23] = -state[6];
   out_7376277586348497689[24] = -state[5];
   out_7376277586348497689[25] = 0;
   out_7376277586348497689[26] = state[3];
   out_7376277586348497689[27] = 0;
   out_7376277586348497689[28] = 0;
   out_7376277586348497689[29] = 0;
   out_7376277586348497689[30] = 0;
   out_7376277586348497689[31] = 1;
   out_7376277586348497689[32] = 0;
   out_7376277586348497689[33] = 0;
   out_7376277586348497689[34] = 1;
   out_7376277586348497689[35] = 0;
   out_7376277586348497689[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7376277586348497689[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7376277586348497689[38] = 0;
   out_7376277586348497689[39] = -state[7];
   out_7376277586348497689[40] = state[6];
   out_7376277586348497689[41] = 0;
   out_7376277586348497689[42] = state[4];
   out_7376277586348497689[43] = -state[3];
   out_7376277586348497689[44] = 0;
   out_7376277586348497689[45] = 0;
   out_7376277586348497689[46] = 0;
   out_7376277586348497689[47] = 0;
   out_7376277586348497689[48] = 0;
   out_7376277586348497689[49] = 0;
   out_7376277586348497689[50] = 1;
   out_7376277586348497689[51] = 0;
   out_7376277586348497689[52] = 0;
   out_7376277586348497689[53] = 1;
}
void h_13(double *state, double *unused, double *out_315930245269025886) {
   out_315930245269025886[0] = state[3];
   out_315930245269025886[1] = state[4];
   out_315930245269025886[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6715509292645553920) {
   out_6715509292645553920[0] = 0;
   out_6715509292645553920[1] = 0;
   out_6715509292645553920[2] = 0;
   out_6715509292645553920[3] = 1;
   out_6715509292645553920[4] = 0;
   out_6715509292645553920[5] = 0;
   out_6715509292645553920[6] = 0;
   out_6715509292645553920[7] = 0;
   out_6715509292645553920[8] = 0;
   out_6715509292645553920[9] = 0;
   out_6715509292645553920[10] = 0;
   out_6715509292645553920[11] = 0;
   out_6715509292645553920[12] = 0;
   out_6715509292645553920[13] = 0;
   out_6715509292645553920[14] = 0;
   out_6715509292645553920[15] = 0;
   out_6715509292645553920[16] = 0;
   out_6715509292645553920[17] = 0;
   out_6715509292645553920[18] = 0;
   out_6715509292645553920[19] = 0;
   out_6715509292645553920[20] = 0;
   out_6715509292645553920[21] = 0;
   out_6715509292645553920[22] = 1;
   out_6715509292645553920[23] = 0;
   out_6715509292645553920[24] = 0;
   out_6715509292645553920[25] = 0;
   out_6715509292645553920[26] = 0;
   out_6715509292645553920[27] = 0;
   out_6715509292645553920[28] = 0;
   out_6715509292645553920[29] = 0;
   out_6715509292645553920[30] = 0;
   out_6715509292645553920[31] = 0;
   out_6715509292645553920[32] = 0;
   out_6715509292645553920[33] = 0;
   out_6715509292645553920[34] = 0;
   out_6715509292645553920[35] = 0;
   out_6715509292645553920[36] = 0;
   out_6715509292645553920[37] = 0;
   out_6715509292645553920[38] = 0;
   out_6715509292645553920[39] = 0;
   out_6715509292645553920[40] = 0;
   out_6715509292645553920[41] = 1;
   out_6715509292645553920[42] = 0;
   out_6715509292645553920[43] = 0;
   out_6715509292645553920[44] = 0;
   out_6715509292645553920[45] = 0;
   out_6715509292645553920[46] = 0;
   out_6715509292645553920[47] = 0;
   out_6715509292645553920[48] = 0;
   out_6715509292645553920[49] = 0;
   out_6715509292645553920[50] = 0;
   out_6715509292645553920[51] = 0;
   out_6715509292645553920[52] = 0;
   out_6715509292645553920[53] = 0;
}
void h_14(double *state, double *unused, double *out_2063098399723881995) {
   out_2063098399723881995[0] = state[6];
   out_2063098399723881995[1] = state[7];
   out_2063098399723881995[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5964542261638402192) {
   out_5964542261638402192[0] = 0;
   out_5964542261638402192[1] = 0;
   out_5964542261638402192[2] = 0;
   out_5964542261638402192[3] = 0;
   out_5964542261638402192[4] = 0;
   out_5964542261638402192[5] = 0;
   out_5964542261638402192[6] = 1;
   out_5964542261638402192[7] = 0;
   out_5964542261638402192[8] = 0;
   out_5964542261638402192[9] = 0;
   out_5964542261638402192[10] = 0;
   out_5964542261638402192[11] = 0;
   out_5964542261638402192[12] = 0;
   out_5964542261638402192[13] = 0;
   out_5964542261638402192[14] = 0;
   out_5964542261638402192[15] = 0;
   out_5964542261638402192[16] = 0;
   out_5964542261638402192[17] = 0;
   out_5964542261638402192[18] = 0;
   out_5964542261638402192[19] = 0;
   out_5964542261638402192[20] = 0;
   out_5964542261638402192[21] = 0;
   out_5964542261638402192[22] = 0;
   out_5964542261638402192[23] = 0;
   out_5964542261638402192[24] = 0;
   out_5964542261638402192[25] = 1;
   out_5964542261638402192[26] = 0;
   out_5964542261638402192[27] = 0;
   out_5964542261638402192[28] = 0;
   out_5964542261638402192[29] = 0;
   out_5964542261638402192[30] = 0;
   out_5964542261638402192[31] = 0;
   out_5964542261638402192[32] = 0;
   out_5964542261638402192[33] = 0;
   out_5964542261638402192[34] = 0;
   out_5964542261638402192[35] = 0;
   out_5964542261638402192[36] = 0;
   out_5964542261638402192[37] = 0;
   out_5964542261638402192[38] = 0;
   out_5964542261638402192[39] = 0;
   out_5964542261638402192[40] = 0;
   out_5964542261638402192[41] = 0;
   out_5964542261638402192[42] = 0;
   out_5964542261638402192[43] = 0;
   out_5964542261638402192[44] = 1;
   out_5964542261638402192[45] = 0;
   out_5964542261638402192[46] = 0;
   out_5964542261638402192[47] = 0;
   out_5964542261638402192[48] = 0;
   out_5964542261638402192[49] = 0;
   out_5964542261638402192[50] = 0;
   out_5964542261638402192[51] = 0;
   out_5964542261638402192[52] = 0;
   out_5964542261638402192[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3282907155992254369) {
  err_fun(nom_x, delta_x, out_3282907155992254369);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8007440566164598863) {
  inv_err_fun(nom_x, true_x, out_8007440566164598863);
}
void pose_H_mod_fun(double *state, double *out_6653561039186937468) {
  H_mod_fun(state, out_6653561039186937468);
}
void pose_f_fun(double *state, double dt, double *out_7651126153720938308) {
  f_fun(state,  dt, out_7651126153720938308);
}
void pose_F_fun(double *state, double dt, double *out_7692481927695124218) {
  F_fun(state,  dt, out_7692481927695124218);
}
void pose_h_4(double *state, double *unused, double *out_5432669855650340103) {
  h_4(state, unused, out_5432669855650340103);
}
void pose_H_4(double *state, double *unused, double *out_8518960955731664895) {
  H_4(state, unused, out_8518960955731664895);
}
void pose_h_10(double *state, double *unused, double *out_6652263043467040843) {
  h_10(state, unused, out_6652263043467040843);
}
void pose_H_10(double *state, double *unused, double *out_7376277586348497689) {
  H_10(state, unused, out_7376277586348497689);
}
void pose_h_13(double *state, double *unused, double *out_315930245269025886) {
  h_13(state, unused, out_315930245269025886);
}
void pose_H_13(double *state, double *unused, double *out_6715509292645553920) {
  H_13(state, unused, out_6715509292645553920);
}
void pose_h_14(double *state, double *unused, double *out_2063098399723881995) {
  h_14(state, unused, out_2063098399723881995);
}
void pose_H_14(double *state, double *unused, double *out_5964542261638402192) {
  H_14(state, unused, out_5964542261638402192);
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
