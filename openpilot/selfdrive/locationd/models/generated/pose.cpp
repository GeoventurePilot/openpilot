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
void err_fun(double *nom_x, double *delta_x, double *out_3734130651231054962) {
   out_3734130651231054962[0] = delta_x[0] + nom_x[0];
   out_3734130651231054962[1] = delta_x[1] + nom_x[1];
   out_3734130651231054962[2] = delta_x[2] + nom_x[2];
   out_3734130651231054962[3] = delta_x[3] + nom_x[3];
   out_3734130651231054962[4] = delta_x[4] + nom_x[4];
   out_3734130651231054962[5] = delta_x[5] + nom_x[5];
   out_3734130651231054962[6] = delta_x[6] + nom_x[6];
   out_3734130651231054962[7] = delta_x[7] + nom_x[7];
   out_3734130651231054962[8] = delta_x[8] + nom_x[8];
   out_3734130651231054962[9] = delta_x[9] + nom_x[9];
   out_3734130651231054962[10] = delta_x[10] + nom_x[10];
   out_3734130651231054962[11] = delta_x[11] + nom_x[11];
   out_3734130651231054962[12] = delta_x[12] + nom_x[12];
   out_3734130651231054962[13] = delta_x[13] + nom_x[13];
   out_3734130651231054962[14] = delta_x[14] + nom_x[14];
   out_3734130651231054962[15] = delta_x[15] + nom_x[15];
   out_3734130651231054962[16] = delta_x[16] + nom_x[16];
   out_3734130651231054962[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5896459527286655184) {
   out_5896459527286655184[0] = -nom_x[0] + true_x[0];
   out_5896459527286655184[1] = -nom_x[1] + true_x[1];
   out_5896459527286655184[2] = -nom_x[2] + true_x[2];
   out_5896459527286655184[3] = -nom_x[3] + true_x[3];
   out_5896459527286655184[4] = -nom_x[4] + true_x[4];
   out_5896459527286655184[5] = -nom_x[5] + true_x[5];
   out_5896459527286655184[6] = -nom_x[6] + true_x[6];
   out_5896459527286655184[7] = -nom_x[7] + true_x[7];
   out_5896459527286655184[8] = -nom_x[8] + true_x[8];
   out_5896459527286655184[9] = -nom_x[9] + true_x[9];
   out_5896459527286655184[10] = -nom_x[10] + true_x[10];
   out_5896459527286655184[11] = -nom_x[11] + true_x[11];
   out_5896459527286655184[12] = -nom_x[12] + true_x[12];
   out_5896459527286655184[13] = -nom_x[13] + true_x[13];
   out_5896459527286655184[14] = -nom_x[14] + true_x[14];
   out_5896459527286655184[15] = -nom_x[15] + true_x[15];
   out_5896459527286655184[16] = -nom_x[16] + true_x[16];
   out_5896459527286655184[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8637316936255376067) {
   out_8637316936255376067[0] = 1.0;
   out_8637316936255376067[1] = 0.0;
   out_8637316936255376067[2] = 0.0;
   out_8637316936255376067[3] = 0.0;
   out_8637316936255376067[4] = 0.0;
   out_8637316936255376067[5] = 0.0;
   out_8637316936255376067[6] = 0.0;
   out_8637316936255376067[7] = 0.0;
   out_8637316936255376067[8] = 0.0;
   out_8637316936255376067[9] = 0.0;
   out_8637316936255376067[10] = 0.0;
   out_8637316936255376067[11] = 0.0;
   out_8637316936255376067[12] = 0.0;
   out_8637316936255376067[13] = 0.0;
   out_8637316936255376067[14] = 0.0;
   out_8637316936255376067[15] = 0.0;
   out_8637316936255376067[16] = 0.0;
   out_8637316936255376067[17] = 0.0;
   out_8637316936255376067[18] = 0.0;
   out_8637316936255376067[19] = 1.0;
   out_8637316936255376067[20] = 0.0;
   out_8637316936255376067[21] = 0.0;
   out_8637316936255376067[22] = 0.0;
   out_8637316936255376067[23] = 0.0;
   out_8637316936255376067[24] = 0.0;
   out_8637316936255376067[25] = 0.0;
   out_8637316936255376067[26] = 0.0;
   out_8637316936255376067[27] = 0.0;
   out_8637316936255376067[28] = 0.0;
   out_8637316936255376067[29] = 0.0;
   out_8637316936255376067[30] = 0.0;
   out_8637316936255376067[31] = 0.0;
   out_8637316936255376067[32] = 0.0;
   out_8637316936255376067[33] = 0.0;
   out_8637316936255376067[34] = 0.0;
   out_8637316936255376067[35] = 0.0;
   out_8637316936255376067[36] = 0.0;
   out_8637316936255376067[37] = 0.0;
   out_8637316936255376067[38] = 1.0;
   out_8637316936255376067[39] = 0.0;
   out_8637316936255376067[40] = 0.0;
   out_8637316936255376067[41] = 0.0;
   out_8637316936255376067[42] = 0.0;
   out_8637316936255376067[43] = 0.0;
   out_8637316936255376067[44] = 0.0;
   out_8637316936255376067[45] = 0.0;
   out_8637316936255376067[46] = 0.0;
   out_8637316936255376067[47] = 0.0;
   out_8637316936255376067[48] = 0.0;
   out_8637316936255376067[49] = 0.0;
   out_8637316936255376067[50] = 0.0;
   out_8637316936255376067[51] = 0.0;
   out_8637316936255376067[52] = 0.0;
   out_8637316936255376067[53] = 0.0;
   out_8637316936255376067[54] = 0.0;
   out_8637316936255376067[55] = 0.0;
   out_8637316936255376067[56] = 0.0;
   out_8637316936255376067[57] = 1.0;
   out_8637316936255376067[58] = 0.0;
   out_8637316936255376067[59] = 0.0;
   out_8637316936255376067[60] = 0.0;
   out_8637316936255376067[61] = 0.0;
   out_8637316936255376067[62] = 0.0;
   out_8637316936255376067[63] = 0.0;
   out_8637316936255376067[64] = 0.0;
   out_8637316936255376067[65] = 0.0;
   out_8637316936255376067[66] = 0.0;
   out_8637316936255376067[67] = 0.0;
   out_8637316936255376067[68] = 0.0;
   out_8637316936255376067[69] = 0.0;
   out_8637316936255376067[70] = 0.0;
   out_8637316936255376067[71] = 0.0;
   out_8637316936255376067[72] = 0.0;
   out_8637316936255376067[73] = 0.0;
   out_8637316936255376067[74] = 0.0;
   out_8637316936255376067[75] = 0.0;
   out_8637316936255376067[76] = 1.0;
   out_8637316936255376067[77] = 0.0;
   out_8637316936255376067[78] = 0.0;
   out_8637316936255376067[79] = 0.0;
   out_8637316936255376067[80] = 0.0;
   out_8637316936255376067[81] = 0.0;
   out_8637316936255376067[82] = 0.0;
   out_8637316936255376067[83] = 0.0;
   out_8637316936255376067[84] = 0.0;
   out_8637316936255376067[85] = 0.0;
   out_8637316936255376067[86] = 0.0;
   out_8637316936255376067[87] = 0.0;
   out_8637316936255376067[88] = 0.0;
   out_8637316936255376067[89] = 0.0;
   out_8637316936255376067[90] = 0.0;
   out_8637316936255376067[91] = 0.0;
   out_8637316936255376067[92] = 0.0;
   out_8637316936255376067[93] = 0.0;
   out_8637316936255376067[94] = 0.0;
   out_8637316936255376067[95] = 1.0;
   out_8637316936255376067[96] = 0.0;
   out_8637316936255376067[97] = 0.0;
   out_8637316936255376067[98] = 0.0;
   out_8637316936255376067[99] = 0.0;
   out_8637316936255376067[100] = 0.0;
   out_8637316936255376067[101] = 0.0;
   out_8637316936255376067[102] = 0.0;
   out_8637316936255376067[103] = 0.0;
   out_8637316936255376067[104] = 0.0;
   out_8637316936255376067[105] = 0.0;
   out_8637316936255376067[106] = 0.0;
   out_8637316936255376067[107] = 0.0;
   out_8637316936255376067[108] = 0.0;
   out_8637316936255376067[109] = 0.0;
   out_8637316936255376067[110] = 0.0;
   out_8637316936255376067[111] = 0.0;
   out_8637316936255376067[112] = 0.0;
   out_8637316936255376067[113] = 0.0;
   out_8637316936255376067[114] = 1.0;
   out_8637316936255376067[115] = 0.0;
   out_8637316936255376067[116] = 0.0;
   out_8637316936255376067[117] = 0.0;
   out_8637316936255376067[118] = 0.0;
   out_8637316936255376067[119] = 0.0;
   out_8637316936255376067[120] = 0.0;
   out_8637316936255376067[121] = 0.0;
   out_8637316936255376067[122] = 0.0;
   out_8637316936255376067[123] = 0.0;
   out_8637316936255376067[124] = 0.0;
   out_8637316936255376067[125] = 0.0;
   out_8637316936255376067[126] = 0.0;
   out_8637316936255376067[127] = 0.0;
   out_8637316936255376067[128] = 0.0;
   out_8637316936255376067[129] = 0.0;
   out_8637316936255376067[130] = 0.0;
   out_8637316936255376067[131] = 0.0;
   out_8637316936255376067[132] = 0.0;
   out_8637316936255376067[133] = 1.0;
   out_8637316936255376067[134] = 0.0;
   out_8637316936255376067[135] = 0.0;
   out_8637316936255376067[136] = 0.0;
   out_8637316936255376067[137] = 0.0;
   out_8637316936255376067[138] = 0.0;
   out_8637316936255376067[139] = 0.0;
   out_8637316936255376067[140] = 0.0;
   out_8637316936255376067[141] = 0.0;
   out_8637316936255376067[142] = 0.0;
   out_8637316936255376067[143] = 0.0;
   out_8637316936255376067[144] = 0.0;
   out_8637316936255376067[145] = 0.0;
   out_8637316936255376067[146] = 0.0;
   out_8637316936255376067[147] = 0.0;
   out_8637316936255376067[148] = 0.0;
   out_8637316936255376067[149] = 0.0;
   out_8637316936255376067[150] = 0.0;
   out_8637316936255376067[151] = 0.0;
   out_8637316936255376067[152] = 1.0;
   out_8637316936255376067[153] = 0.0;
   out_8637316936255376067[154] = 0.0;
   out_8637316936255376067[155] = 0.0;
   out_8637316936255376067[156] = 0.0;
   out_8637316936255376067[157] = 0.0;
   out_8637316936255376067[158] = 0.0;
   out_8637316936255376067[159] = 0.0;
   out_8637316936255376067[160] = 0.0;
   out_8637316936255376067[161] = 0.0;
   out_8637316936255376067[162] = 0.0;
   out_8637316936255376067[163] = 0.0;
   out_8637316936255376067[164] = 0.0;
   out_8637316936255376067[165] = 0.0;
   out_8637316936255376067[166] = 0.0;
   out_8637316936255376067[167] = 0.0;
   out_8637316936255376067[168] = 0.0;
   out_8637316936255376067[169] = 0.0;
   out_8637316936255376067[170] = 0.0;
   out_8637316936255376067[171] = 1.0;
   out_8637316936255376067[172] = 0.0;
   out_8637316936255376067[173] = 0.0;
   out_8637316936255376067[174] = 0.0;
   out_8637316936255376067[175] = 0.0;
   out_8637316936255376067[176] = 0.0;
   out_8637316936255376067[177] = 0.0;
   out_8637316936255376067[178] = 0.0;
   out_8637316936255376067[179] = 0.0;
   out_8637316936255376067[180] = 0.0;
   out_8637316936255376067[181] = 0.0;
   out_8637316936255376067[182] = 0.0;
   out_8637316936255376067[183] = 0.0;
   out_8637316936255376067[184] = 0.0;
   out_8637316936255376067[185] = 0.0;
   out_8637316936255376067[186] = 0.0;
   out_8637316936255376067[187] = 0.0;
   out_8637316936255376067[188] = 0.0;
   out_8637316936255376067[189] = 0.0;
   out_8637316936255376067[190] = 1.0;
   out_8637316936255376067[191] = 0.0;
   out_8637316936255376067[192] = 0.0;
   out_8637316936255376067[193] = 0.0;
   out_8637316936255376067[194] = 0.0;
   out_8637316936255376067[195] = 0.0;
   out_8637316936255376067[196] = 0.0;
   out_8637316936255376067[197] = 0.0;
   out_8637316936255376067[198] = 0.0;
   out_8637316936255376067[199] = 0.0;
   out_8637316936255376067[200] = 0.0;
   out_8637316936255376067[201] = 0.0;
   out_8637316936255376067[202] = 0.0;
   out_8637316936255376067[203] = 0.0;
   out_8637316936255376067[204] = 0.0;
   out_8637316936255376067[205] = 0.0;
   out_8637316936255376067[206] = 0.0;
   out_8637316936255376067[207] = 0.0;
   out_8637316936255376067[208] = 0.0;
   out_8637316936255376067[209] = 1.0;
   out_8637316936255376067[210] = 0.0;
   out_8637316936255376067[211] = 0.0;
   out_8637316936255376067[212] = 0.0;
   out_8637316936255376067[213] = 0.0;
   out_8637316936255376067[214] = 0.0;
   out_8637316936255376067[215] = 0.0;
   out_8637316936255376067[216] = 0.0;
   out_8637316936255376067[217] = 0.0;
   out_8637316936255376067[218] = 0.0;
   out_8637316936255376067[219] = 0.0;
   out_8637316936255376067[220] = 0.0;
   out_8637316936255376067[221] = 0.0;
   out_8637316936255376067[222] = 0.0;
   out_8637316936255376067[223] = 0.0;
   out_8637316936255376067[224] = 0.0;
   out_8637316936255376067[225] = 0.0;
   out_8637316936255376067[226] = 0.0;
   out_8637316936255376067[227] = 0.0;
   out_8637316936255376067[228] = 1.0;
   out_8637316936255376067[229] = 0.0;
   out_8637316936255376067[230] = 0.0;
   out_8637316936255376067[231] = 0.0;
   out_8637316936255376067[232] = 0.0;
   out_8637316936255376067[233] = 0.0;
   out_8637316936255376067[234] = 0.0;
   out_8637316936255376067[235] = 0.0;
   out_8637316936255376067[236] = 0.0;
   out_8637316936255376067[237] = 0.0;
   out_8637316936255376067[238] = 0.0;
   out_8637316936255376067[239] = 0.0;
   out_8637316936255376067[240] = 0.0;
   out_8637316936255376067[241] = 0.0;
   out_8637316936255376067[242] = 0.0;
   out_8637316936255376067[243] = 0.0;
   out_8637316936255376067[244] = 0.0;
   out_8637316936255376067[245] = 0.0;
   out_8637316936255376067[246] = 0.0;
   out_8637316936255376067[247] = 1.0;
   out_8637316936255376067[248] = 0.0;
   out_8637316936255376067[249] = 0.0;
   out_8637316936255376067[250] = 0.0;
   out_8637316936255376067[251] = 0.0;
   out_8637316936255376067[252] = 0.0;
   out_8637316936255376067[253] = 0.0;
   out_8637316936255376067[254] = 0.0;
   out_8637316936255376067[255] = 0.0;
   out_8637316936255376067[256] = 0.0;
   out_8637316936255376067[257] = 0.0;
   out_8637316936255376067[258] = 0.0;
   out_8637316936255376067[259] = 0.0;
   out_8637316936255376067[260] = 0.0;
   out_8637316936255376067[261] = 0.0;
   out_8637316936255376067[262] = 0.0;
   out_8637316936255376067[263] = 0.0;
   out_8637316936255376067[264] = 0.0;
   out_8637316936255376067[265] = 0.0;
   out_8637316936255376067[266] = 1.0;
   out_8637316936255376067[267] = 0.0;
   out_8637316936255376067[268] = 0.0;
   out_8637316936255376067[269] = 0.0;
   out_8637316936255376067[270] = 0.0;
   out_8637316936255376067[271] = 0.0;
   out_8637316936255376067[272] = 0.0;
   out_8637316936255376067[273] = 0.0;
   out_8637316936255376067[274] = 0.0;
   out_8637316936255376067[275] = 0.0;
   out_8637316936255376067[276] = 0.0;
   out_8637316936255376067[277] = 0.0;
   out_8637316936255376067[278] = 0.0;
   out_8637316936255376067[279] = 0.0;
   out_8637316936255376067[280] = 0.0;
   out_8637316936255376067[281] = 0.0;
   out_8637316936255376067[282] = 0.0;
   out_8637316936255376067[283] = 0.0;
   out_8637316936255376067[284] = 0.0;
   out_8637316936255376067[285] = 1.0;
   out_8637316936255376067[286] = 0.0;
   out_8637316936255376067[287] = 0.0;
   out_8637316936255376067[288] = 0.0;
   out_8637316936255376067[289] = 0.0;
   out_8637316936255376067[290] = 0.0;
   out_8637316936255376067[291] = 0.0;
   out_8637316936255376067[292] = 0.0;
   out_8637316936255376067[293] = 0.0;
   out_8637316936255376067[294] = 0.0;
   out_8637316936255376067[295] = 0.0;
   out_8637316936255376067[296] = 0.0;
   out_8637316936255376067[297] = 0.0;
   out_8637316936255376067[298] = 0.0;
   out_8637316936255376067[299] = 0.0;
   out_8637316936255376067[300] = 0.0;
   out_8637316936255376067[301] = 0.0;
   out_8637316936255376067[302] = 0.0;
   out_8637316936255376067[303] = 0.0;
   out_8637316936255376067[304] = 1.0;
   out_8637316936255376067[305] = 0.0;
   out_8637316936255376067[306] = 0.0;
   out_8637316936255376067[307] = 0.0;
   out_8637316936255376067[308] = 0.0;
   out_8637316936255376067[309] = 0.0;
   out_8637316936255376067[310] = 0.0;
   out_8637316936255376067[311] = 0.0;
   out_8637316936255376067[312] = 0.0;
   out_8637316936255376067[313] = 0.0;
   out_8637316936255376067[314] = 0.0;
   out_8637316936255376067[315] = 0.0;
   out_8637316936255376067[316] = 0.0;
   out_8637316936255376067[317] = 0.0;
   out_8637316936255376067[318] = 0.0;
   out_8637316936255376067[319] = 0.0;
   out_8637316936255376067[320] = 0.0;
   out_8637316936255376067[321] = 0.0;
   out_8637316936255376067[322] = 0.0;
   out_8637316936255376067[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3701628627470130043) {
   out_3701628627470130043[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3701628627470130043[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3701628627470130043[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3701628627470130043[3] = dt*state[12] + state[3];
   out_3701628627470130043[4] = dt*state[13] + state[4];
   out_3701628627470130043[5] = dt*state[14] + state[5];
   out_3701628627470130043[6] = state[6];
   out_3701628627470130043[7] = state[7];
   out_3701628627470130043[8] = state[8];
   out_3701628627470130043[9] = state[9];
   out_3701628627470130043[10] = state[10];
   out_3701628627470130043[11] = state[11];
   out_3701628627470130043[12] = state[12];
   out_3701628627470130043[13] = state[13];
   out_3701628627470130043[14] = state[14];
   out_3701628627470130043[15] = state[15];
   out_3701628627470130043[16] = state[16];
   out_3701628627470130043[17] = state[17];
}
void F_fun(double *state, double dt, double *out_604671752671676864) {
   out_604671752671676864[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_604671752671676864[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_604671752671676864[2] = 0;
   out_604671752671676864[3] = 0;
   out_604671752671676864[4] = 0;
   out_604671752671676864[5] = 0;
   out_604671752671676864[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_604671752671676864[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_604671752671676864[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_604671752671676864[9] = 0;
   out_604671752671676864[10] = 0;
   out_604671752671676864[11] = 0;
   out_604671752671676864[12] = 0;
   out_604671752671676864[13] = 0;
   out_604671752671676864[14] = 0;
   out_604671752671676864[15] = 0;
   out_604671752671676864[16] = 0;
   out_604671752671676864[17] = 0;
   out_604671752671676864[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_604671752671676864[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_604671752671676864[20] = 0;
   out_604671752671676864[21] = 0;
   out_604671752671676864[22] = 0;
   out_604671752671676864[23] = 0;
   out_604671752671676864[24] = 0;
   out_604671752671676864[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_604671752671676864[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_604671752671676864[27] = 0;
   out_604671752671676864[28] = 0;
   out_604671752671676864[29] = 0;
   out_604671752671676864[30] = 0;
   out_604671752671676864[31] = 0;
   out_604671752671676864[32] = 0;
   out_604671752671676864[33] = 0;
   out_604671752671676864[34] = 0;
   out_604671752671676864[35] = 0;
   out_604671752671676864[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_604671752671676864[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_604671752671676864[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_604671752671676864[39] = 0;
   out_604671752671676864[40] = 0;
   out_604671752671676864[41] = 0;
   out_604671752671676864[42] = 0;
   out_604671752671676864[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_604671752671676864[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_604671752671676864[45] = 0;
   out_604671752671676864[46] = 0;
   out_604671752671676864[47] = 0;
   out_604671752671676864[48] = 0;
   out_604671752671676864[49] = 0;
   out_604671752671676864[50] = 0;
   out_604671752671676864[51] = 0;
   out_604671752671676864[52] = 0;
   out_604671752671676864[53] = 0;
   out_604671752671676864[54] = 0;
   out_604671752671676864[55] = 0;
   out_604671752671676864[56] = 0;
   out_604671752671676864[57] = 1;
   out_604671752671676864[58] = 0;
   out_604671752671676864[59] = 0;
   out_604671752671676864[60] = 0;
   out_604671752671676864[61] = 0;
   out_604671752671676864[62] = 0;
   out_604671752671676864[63] = 0;
   out_604671752671676864[64] = 0;
   out_604671752671676864[65] = 0;
   out_604671752671676864[66] = dt;
   out_604671752671676864[67] = 0;
   out_604671752671676864[68] = 0;
   out_604671752671676864[69] = 0;
   out_604671752671676864[70] = 0;
   out_604671752671676864[71] = 0;
   out_604671752671676864[72] = 0;
   out_604671752671676864[73] = 0;
   out_604671752671676864[74] = 0;
   out_604671752671676864[75] = 0;
   out_604671752671676864[76] = 1;
   out_604671752671676864[77] = 0;
   out_604671752671676864[78] = 0;
   out_604671752671676864[79] = 0;
   out_604671752671676864[80] = 0;
   out_604671752671676864[81] = 0;
   out_604671752671676864[82] = 0;
   out_604671752671676864[83] = 0;
   out_604671752671676864[84] = 0;
   out_604671752671676864[85] = dt;
   out_604671752671676864[86] = 0;
   out_604671752671676864[87] = 0;
   out_604671752671676864[88] = 0;
   out_604671752671676864[89] = 0;
   out_604671752671676864[90] = 0;
   out_604671752671676864[91] = 0;
   out_604671752671676864[92] = 0;
   out_604671752671676864[93] = 0;
   out_604671752671676864[94] = 0;
   out_604671752671676864[95] = 1;
   out_604671752671676864[96] = 0;
   out_604671752671676864[97] = 0;
   out_604671752671676864[98] = 0;
   out_604671752671676864[99] = 0;
   out_604671752671676864[100] = 0;
   out_604671752671676864[101] = 0;
   out_604671752671676864[102] = 0;
   out_604671752671676864[103] = 0;
   out_604671752671676864[104] = dt;
   out_604671752671676864[105] = 0;
   out_604671752671676864[106] = 0;
   out_604671752671676864[107] = 0;
   out_604671752671676864[108] = 0;
   out_604671752671676864[109] = 0;
   out_604671752671676864[110] = 0;
   out_604671752671676864[111] = 0;
   out_604671752671676864[112] = 0;
   out_604671752671676864[113] = 0;
   out_604671752671676864[114] = 1;
   out_604671752671676864[115] = 0;
   out_604671752671676864[116] = 0;
   out_604671752671676864[117] = 0;
   out_604671752671676864[118] = 0;
   out_604671752671676864[119] = 0;
   out_604671752671676864[120] = 0;
   out_604671752671676864[121] = 0;
   out_604671752671676864[122] = 0;
   out_604671752671676864[123] = 0;
   out_604671752671676864[124] = 0;
   out_604671752671676864[125] = 0;
   out_604671752671676864[126] = 0;
   out_604671752671676864[127] = 0;
   out_604671752671676864[128] = 0;
   out_604671752671676864[129] = 0;
   out_604671752671676864[130] = 0;
   out_604671752671676864[131] = 0;
   out_604671752671676864[132] = 0;
   out_604671752671676864[133] = 1;
   out_604671752671676864[134] = 0;
   out_604671752671676864[135] = 0;
   out_604671752671676864[136] = 0;
   out_604671752671676864[137] = 0;
   out_604671752671676864[138] = 0;
   out_604671752671676864[139] = 0;
   out_604671752671676864[140] = 0;
   out_604671752671676864[141] = 0;
   out_604671752671676864[142] = 0;
   out_604671752671676864[143] = 0;
   out_604671752671676864[144] = 0;
   out_604671752671676864[145] = 0;
   out_604671752671676864[146] = 0;
   out_604671752671676864[147] = 0;
   out_604671752671676864[148] = 0;
   out_604671752671676864[149] = 0;
   out_604671752671676864[150] = 0;
   out_604671752671676864[151] = 0;
   out_604671752671676864[152] = 1;
   out_604671752671676864[153] = 0;
   out_604671752671676864[154] = 0;
   out_604671752671676864[155] = 0;
   out_604671752671676864[156] = 0;
   out_604671752671676864[157] = 0;
   out_604671752671676864[158] = 0;
   out_604671752671676864[159] = 0;
   out_604671752671676864[160] = 0;
   out_604671752671676864[161] = 0;
   out_604671752671676864[162] = 0;
   out_604671752671676864[163] = 0;
   out_604671752671676864[164] = 0;
   out_604671752671676864[165] = 0;
   out_604671752671676864[166] = 0;
   out_604671752671676864[167] = 0;
   out_604671752671676864[168] = 0;
   out_604671752671676864[169] = 0;
   out_604671752671676864[170] = 0;
   out_604671752671676864[171] = 1;
   out_604671752671676864[172] = 0;
   out_604671752671676864[173] = 0;
   out_604671752671676864[174] = 0;
   out_604671752671676864[175] = 0;
   out_604671752671676864[176] = 0;
   out_604671752671676864[177] = 0;
   out_604671752671676864[178] = 0;
   out_604671752671676864[179] = 0;
   out_604671752671676864[180] = 0;
   out_604671752671676864[181] = 0;
   out_604671752671676864[182] = 0;
   out_604671752671676864[183] = 0;
   out_604671752671676864[184] = 0;
   out_604671752671676864[185] = 0;
   out_604671752671676864[186] = 0;
   out_604671752671676864[187] = 0;
   out_604671752671676864[188] = 0;
   out_604671752671676864[189] = 0;
   out_604671752671676864[190] = 1;
   out_604671752671676864[191] = 0;
   out_604671752671676864[192] = 0;
   out_604671752671676864[193] = 0;
   out_604671752671676864[194] = 0;
   out_604671752671676864[195] = 0;
   out_604671752671676864[196] = 0;
   out_604671752671676864[197] = 0;
   out_604671752671676864[198] = 0;
   out_604671752671676864[199] = 0;
   out_604671752671676864[200] = 0;
   out_604671752671676864[201] = 0;
   out_604671752671676864[202] = 0;
   out_604671752671676864[203] = 0;
   out_604671752671676864[204] = 0;
   out_604671752671676864[205] = 0;
   out_604671752671676864[206] = 0;
   out_604671752671676864[207] = 0;
   out_604671752671676864[208] = 0;
   out_604671752671676864[209] = 1;
   out_604671752671676864[210] = 0;
   out_604671752671676864[211] = 0;
   out_604671752671676864[212] = 0;
   out_604671752671676864[213] = 0;
   out_604671752671676864[214] = 0;
   out_604671752671676864[215] = 0;
   out_604671752671676864[216] = 0;
   out_604671752671676864[217] = 0;
   out_604671752671676864[218] = 0;
   out_604671752671676864[219] = 0;
   out_604671752671676864[220] = 0;
   out_604671752671676864[221] = 0;
   out_604671752671676864[222] = 0;
   out_604671752671676864[223] = 0;
   out_604671752671676864[224] = 0;
   out_604671752671676864[225] = 0;
   out_604671752671676864[226] = 0;
   out_604671752671676864[227] = 0;
   out_604671752671676864[228] = 1;
   out_604671752671676864[229] = 0;
   out_604671752671676864[230] = 0;
   out_604671752671676864[231] = 0;
   out_604671752671676864[232] = 0;
   out_604671752671676864[233] = 0;
   out_604671752671676864[234] = 0;
   out_604671752671676864[235] = 0;
   out_604671752671676864[236] = 0;
   out_604671752671676864[237] = 0;
   out_604671752671676864[238] = 0;
   out_604671752671676864[239] = 0;
   out_604671752671676864[240] = 0;
   out_604671752671676864[241] = 0;
   out_604671752671676864[242] = 0;
   out_604671752671676864[243] = 0;
   out_604671752671676864[244] = 0;
   out_604671752671676864[245] = 0;
   out_604671752671676864[246] = 0;
   out_604671752671676864[247] = 1;
   out_604671752671676864[248] = 0;
   out_604671752671676864[249] = 0;
   out_604671752671676864[250] = 0;
   out_604671752671676864[251] = 0;
   out_604671752671676864[252] = 0;
   out_604671752671676864[253] = 0;
   out_604671752671676864[254] = 0;
   out_604671752671676864[255] = 0;
   out_604671752671676864[256] = 0;
   out_604671752671676864[257] = 0;
   out_604671752671676864[258] = 0;
   out_604671752671676864[259] = 0;
   out_604671752671676864[260] = 0;
   out_604671752671676864[261] = 0;
   out_604671752671676864[262] = 0;
   out_604671752671676864[263] = 0;
   out_604671752671676864[264] = 0;
   out_604671752671676864[265] = 0;
   out_604671752671676864[266] = 1;
   out_604671752671676864[267] = 0;
   out_604671752671676864[268] = 0;
   out_604671752671676864[269] = 0;
   out_604671752671676864[270] = 0;
   out_604671752671676864[271] = 0;
   out_604671752671676864[272] = 0;
   out_604671752671676864[273] = 0;
   out_604671752671676864[274] = 0;
   out_604671752671676864[275] = 0;
   out_604671752671676864[276] = 0;
   out_604671752671676864[277] = 0;
   out_604671752671676864[278] = 0;
   out_604671752671676864[279] = 0;
   out_604671752671676864[280] = 0;
   out_604671752671676864[281] = 0;
   out_604671752671676864[282] = 0;
   out_604671752671676864[283] = 0;
   out_604671752671676864[284] = 0;
   out_604671752671676864[285] = 1;
   out_604671752671676864[286] = 0;
   out_604671752671676864[287] = 0;
   out_604671752671676864[288] = 0;
   out_604671752671676864[289] = 0;
   out_604671752671676864[290] = 0;
   out_604671752671676864[291] = 0;
   out_604671752671676864[292] = 0;
   out_604671752671676864[293] = 0;
   out_604671752671676864[294] = 0;
   out_604671752671676864[295] = 0;
   out_604671752671676864[296] = 0;
   out_604671752671676864[297] = 0;
   out_604671752671676864[298] = 0;
   out_604671752671676864[299] = 0;
   out_604671752671676864[300] = 0;
   out_604671752671676864[301] = 0;
   out_604671752671676864[302] = 0;
   out_604671752671676864[303] = 0;
   out_604671752671676864[304] = 1;
   out_604671752671676864[305] = 0;
   out_604671752671676864[306] = 0;
   out_604671752671676864[307] = 0;
   out_604671752671676864[308] = 0;
   out_604671752671676864[309] = 0;
   out_604671752671676864[310] = 0;
   out_604671752671676864[311] = 0;
   out_604671752671676864[312] = 0;
   out_604671752671676864[313] = 0;
   out_604671752671676864[314] = 0;
   out_604671752671676864[315] = 0;
   out_604671752671676864[316] = 0;
   out_604671752671676864[317] = 0;
   out_604671752671676864[318] = 0;
   out_604671752671676864[319] = 0;
   out_604671752671676864[320] = 0;
   out_604671752671676864[321] = 0;
   out_604671752671676864[322] = 0;
   out_604671752671676864[323] = 1;
}
void h_4(double *state, double *unused, double *out_5442340641748958788) {
   out_5442340641748958788[0] = state[6] + state[9];
   out_5442340641748958788[1] = state[7] + state[10];
   out_5442340641748958788[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_388518691910432711) {
   out_388518691910432711[0] = 0;
   out_388518691910432711[1] = 0;
   out_388518691910432711[2] = 0;
   out_388518691910432711[3] = 0;
   out_388518691910432711[4] = 0;
   out_388518691910432711[5] = 0;
   out_388518691910432711[6] = 1;
   out_388518691910432711[7] = 0;
   out_388518691910432711[8] = 0;
   out_388518691910432711[9] = 1;
   out_388518691910432711[10] = 0;
   out_388518691910432711[11] = 0;
   out_388518691910432711[12] = 0;
   out_388518691910432711[13] = 0;
   out_388518691910432711[14] = 0;
   out_388518691910432711[15] = 0;
   out_388518691910432711[16] = 0;
   out_388518691910432711[17] = 0;
   out_388518691910432711[18] = 0;
   out_388518691910432711[19] = 0;
   out_388518691910432711[20] = 0;
   out_388518691910432711[21] = 0;
   out_388518691910432711[22] = 0;
   out_388518691910432711[23] = 0;
   out_388518691910432711[24] = 0;
   out_388518691910432711[25] = 1;
   out_388518691910432711[26] = 0;
   out_388518691910432711[27] = 0;
   out_388518691910432711[28] = 1;
   out_388518691910432711[29] = 0;
   out_388518691910432711[30] = 0;
   out_388518691910432711[31] = 0;
   out_388518691910432711[32] = 0;
   out_388518691910432711[33] = 0;
   out_388518691910432711[34] = 0;
   out_388518691910432711[35] = 0;
   out_388518691910432711[36] = 0;
   out_388518691910432711[37] = 0;
   out_388518691910432711[38] = 0;
   out_388518691910432711[39] = 0;
   out_388518691910432711[40] = 0;
   out_388518691910432711[41] = 0;
   out_388518691910432711[42] = 0;
   out_388518691910432711[43] = 0;
   out_388518691910432711[44] = 1;
   out_388518691910432711[45] = 0;
   out_388518691910432711[46] = 0;
   out_388518691910432711[47] = 1;
   out_388518691910432711[48] = 0;
   out_388518691910432711[49] = 0;
   out_388518691910432711[50] = 0;
   out_388518691910432711[51] = 0;
   out_388518691910432711[52] = 0;
   out_388518691910432711[53] = 0;
}
void h_10(double *state, double *unused, double *out_2479332079602463786) {
   out_2479332079602463786[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2479332079602463786[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2479332079602463786[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3723948342489337204) {
   out_3723948342489337204[0] = 0;
   out_3723948342489337204[1] = 9.8100000000000005*cos(state[1]);
   out_3723948342489337204[2] = 0;
   out_3723948342489337204[3] = 0;
   out_3723948342489337204[4] = -state[8];
   out_3723948342489337204[5] = state[7];
   out_3723948342489337204[6] = 0;
   out_3723948342489337204[7] = state[5];
   out_3723948342489337204[8] = -state[4];
   out_3723948342489337204[9] = 0;
   out_3723948342489337204[10] = 0;
   out_3723948342489337204[11] = 0;
   out_3723948342489337204[12] = 1;
   out_3723948342489337204[13] = 0;
   out_3723948342489337204[14] = 0;
   out_3723948342489337204[15] = 1;
   out_3723948342489337204[16] = 0;
   out_3723948342489337204[17] = 0;
   out_3723948342489337204[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3723948342489337204[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3723948342489337204[20] = 0;
   out_3723948342489337204[21] = state[8];
   out_3723948342489337204[22] = 0;
   out_3723948342489337204[23] = -state[6];
   out_3723948342489337204[24] = -state[5];
   out_3723948342489337204[25] = 0;
   out_3723948342489337204[26] = state[3];
   out_3723948342489337204[27] = 0;
   out_3723948342489337204[28] = 0;
   out_3723948342489337204[29] = 0;
   out_3723948342489337204[30] = 0;
   out_3723948342489337204[31] = 1;
   out_3723948342489337204[32] = 0;
   out_3723948342489337204[33] = 0;
   out_3723948342489337204[34] = 1;
   out_3723948342489337204[35] = 0;
   out_3723948342489337204[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3723948342489337204[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3723948342489337204[38] = 0;
   out_3723948342489337204[39] = -state[7];
   out_3723948342489337204[40] = state[6];
   out_3723948342489337204[41] = 0;
   out_3723948342489337204[42] = state[4];
   out_3723948342489337204[43] = -state[3];
   out_3723948342489337204[44] = 0;
   out_3723948342489337204[45] = 0;
   out_3723948342489337204[46] = 0;
   out_3723948342489337204[47] = 0;
   out_3723948342489337204[48] = 0;
   out_3723948342489337204[49] = 0;
   out_3723948342489337204[50] = 1;
   out_3723948342489337204[51] = 0;
   out_3723948342489337204[52] = 0;
   out_3723948342489337204[53] = 1;
}
void h_13(double *state, double *unused, double *out_4298629881542418775) {
   out_4298629881542418775[0] = state[3];
   out_4298629881542418775[1] = state[4];
   out_4298629881542418775[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2823755133421900090) {
   out_2823755133421900090[0] = 0;
   out_2823755133421900090[1] = 0;
   out_2823755133421900090[2] = 0;
   out_2823755133421900090[3] = 1;
   out_2823755133421900090[4] = 0;
   out_2823755133421900090[5] = 0;
   out_2823755133421900090[6] = 0;
   out_2823755133421900090[7] = 0;
   out_2823755133421900090[8] = 0;
   out_2823755133421900090[9] = 0;
   out_2823755133421900090[10] = 0;
   out_2823755133421900090[11] = 0;
   out_2823755133421900090[12] = 0;
   out_2823755133421900090[13] = 0;
   out_2823755133421900090[14] = 0;
   out_2823755133421900090[15] = 0;
   out_2823755133421900090[16] = 0;
   out_2823755133421900090[17] = 0;
   out_2823755133421900090[18] = 0;
   out_2823755133421900090[19] = 0;
   out_2823755133421900090[20] = 0;
   out_2823755133421900090[21] = 0;
   out_2823755133421900090[22] = 1;
   out_2823755133421900090[23] = 0;
   out_2823755133421900090[24] = 0;
   out_2823755133421900090[25] = 0;
   out_2823755133421900090[26] = 0;
   out_2823755133421900090[27] = 0;
   out_2823755133421900090[28] = 0;
   out_2823755133421900090[29] = 0;
   out_2823755133421900090[30] = 0;
   out_2823755133421900090[31] = 0;
   out_2823755133421900090[32] = 0;
   out_2823755133421900090[33] = 0;
   out_2823755133421900090[34] = 0;
   out_2823755133421900090[35] = 0;
   out_2823755133421900090[36] = 0;
   out_2823755133421900090[37] = 0;
   out_2823755133421900090[38] = 0;
   out_2823755133421900090[39] = 0;
   out_2823755133421900090[40] = 0;
   out_2823755133421900090[41] = 1;
   out_2823755133421900090[42] = 0;
   out_2823755133421900090[43] = 0;
   out_2823755133421900090[44] = 0;
   out_2823755133421900090[45] = 0;
   out_2823755133421900090[46] = 0;
   out_2823755133421900090[47] = 0;
   out_2823755133421900090[48] = 0;
   out_2823755133421900090[49] = 0;
   out_2823755133421900090[50] = 0;
   out_2823755133421900090[51] = 0;
   out_2823755133421900090[52] = 0;
   out_2823755133421900090[53] = 0;
}
void h_14(double *state, double *unused, double *out_8004311434649776457) {
   out_8004311434649776457[0] = state[6];
   out_8004311434649776457[1] = state[7];
   out_8004311434649776457[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3574722164429051818) {
   out_3574722164429051818[0] = 0;
   out_3574722164429051818[1] = 0;
   out_3574722164429051818[2] = 0;
   out_3574722164429051818[3] = 0;
   out_3574722164429051818[4] = 0;
   out_3574722164429051818[5] = 0;
   out_3574722164429051818[6] = 1;
   out_3574722164429051818[7] = 0;
   out_3574722164429051818[8] = 0;
   out_3574722164429051818[9] = 0;
   out_3574722164429051818[10] = 0;
   out_3574722164429051818[11] = 0;
   out_3574722164429051818[12] = 0;
   out_3574722164429051818[13] = 0;
   out_3574722164429051818[14] = 0;
   out_3574722164429051818[15] = 0;
   out_3574722164429051818[16] = 0;
   out_3574722164429051818[17] = 0;
   out_3574722164429051818[18] = 0;
   out_3574722164429051818[19] = 0;
   out_3574722164429051818[20] = 0;
   out_3574722164429051818[21] = 0;
   out_3574722164429051818[22] = 0;
   out_3574722164429051818[23] = 0;
   out_3574722164429051818[24] = 0;
   out_3574722164429051818[25] = 1;
   out_3574722164429051818[26] = 0;
   out_3574722164429051818[27] = 0;
   out_3574722164429051818[28] = 0;
   out_3574722164429051818[29] = 0;
   out_3574722164429051818[30] = 0;
   out_3574722164429051818[31] = 0;
   out_3574722164429051818[32] = 0;
   out_3574722164429051818[33] = 0;
   out_3574722164429051818[34] = 0;
   out_3574722164429051818[35] = 0;
   out_3574722164429051818[36] = 0;
   out_3574722164429051818[37] = 0;
   out_3574722164429051818[38] = 0;
   out_3574722164429051818[39] = 0;
   out_3574722164429051818[40] = 0;
   out_3574722164429051818[41] = 0;
   out_3574722164429051818[42] = 0;
   out_3574722164429051818[43] = 0;
   out_3574722164429051818[44] = 1;
   out_3574722164429051818[45] = 0;
   out_3574722164429051818[46] = 0;
   out_3574722164429051818[47] = 0;
   out_3574722164429051818[48] = 0;
   out_3574722164429051818[49] = 0;
   out_3574722164429051818[50] = 0;
   out_3574722164429051818[51] = 0;
   out_3574722164429051818[52] = 0;
   out_3574722164429051818[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3734130651231054962) {
  err_fun(nom_x, delta_x, out_3734130651231054962);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5896459527286655184) {
  inv_err_fun(nom_x, true_x, out_5896459527286655184);
}
void pose_H_mod_fun(double *state, double *out_8637316936255376067) {
  H_mod_fun(state, out_8637316936255376067);
}
void pose_f_fun(double *state, double dt, double *out_3701628627470130043) {
  f_fun(state,  dt, out_3701628627470130043);
}
void pose_F_fun(double *state, double dt, double *out_604671752671676864) {
  F_fun(state,  dt, out_604671752671676864);
}
void pose_h_4(double *state, double *unused, double *out_5442340641748958788) {
  h_4(state, unused, out_5442340641748958788);
}
void pose_H_4(double *state, double *unused, double *out_388518691910432711) {
  H_4(state, unused, out_388518691910432711);
}
void pose_h_10(double *state, double *unused, double *out_2479332079602463786) {
  h_10(state, unused, out_2479332079602463786);
}
void pose_H_10(double *state, double *unused, double *out_3723948342489337204) {
  H_10(state, unused, out_3723948342489337204);
}
void pose_h_13(double *state, double *unused, double *out_4298629881542418775) {
  h_13(state, unused, out_4298629881542418775);
}
void pose_H_13(double *state, double *unused, double *out_2823755133421900090) {
  H_13(state, unused, out_2823755133421900090);
}
void pose_h_14(double *state, double *unused, double *out_8004311434649776457) {
  h_14(state, unused, out_8004311434649776457);
}
void pose_H_14(double *state, double *unused, double *out_3574722164429051818) {
  H_14(state, unused, out_3574722164429051818);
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
