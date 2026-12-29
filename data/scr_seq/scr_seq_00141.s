.include "asm/include/interop_macros.inc"

.include "asm/include/scriptmacros.inc"
.include "asm/include/flags.inc"
.include "asm/include/soundeffects.inc"
.include "asm/include/vars.inc"

.include "asm/include/events.inc"
.include "asm/include/game_stats.inc"
.include "asm/include/maps.inc"
.include "asm/include/map_sections.inc"
.include "asm/include/movements.inc"
.include "asm/include/rankings.inc"
.include "asm/include/spawns.inc"
.include "asm/include/std_scripts.inc"
.include "asm/include/trainers.inc"

#include "constants/item.h"
#include "constants/moves.h"
#include "constants/species.h"


// text archive to grab from: 199.txt

.data


scrdef scr_seq_0141_000
scrdef scr_seq_0141_001
scrdef scr_seq_0141_002
scrdef scr_seq_0141_003
scrdef scr_seq_0141_004
scrdef scr_seq_0141_005
scrdef scr_seq_0141_006
scrdef scr_seq_0141_007
scrdef scr_seq_0141_008
scrdef scr_seq_0141_009
scrdef scr_seq_0141_010
scrdef scr_seq_0141_011
scrdef scr_seq_0141_012
scrdef scr_seq_0141_013
scrdef scr_seq_0141_014
scrdef scr_seq_0141_015
scrdef scr_seq_0141_016
scrdef scr_seq_0141_017
scrdef scr_seq_0141_018
scrdef scr_seq_0141_019
scrdef scr_seq_0141_020
scrdef scr_seq_0141_021
scrdef scr_seq_0141_022
scrdef scr_seq_0141_023
scrdef scr_seq_0141_024
scrdef scr_seq_0141_025
scrdef scr_seq_0141_026
scrdef scr_seq_0141_027
scrdef scr_seq_0141_028
scrdef scr_seq_0141_029
scrdef scr_seq_0141_030
scrdef scr_seq_0141_031
scrdef scr_seq_0141_032
scrdef scr_seq_0141_033
scrdef scr_seq_0141_034
scrdef scr_seq_0141_035
scrdef scr_seq_0141_036
scrdef scr_seq_0141_037
scrdef scr_seq_0141_038
scrdef scr_seq_0141_039
scrdef scr_seq_0141_040
scrdef scr_seq_0141_041
scrdef scr_seq_0141_042
scrdef scr_seq_0141_043
scrdef scr_seq_0141_044
scrdef scr_seq_0141_045
scrdef scr_seq_0141_046
scrdef scr_seq_0141_047
scrdef scr_seq_0141_048
scrdef scr_seq_0141_049
scrdef scr_seq_0141_050
scrdef scr_seq_0141_051
scrdef scr_seq_0141_052
scrdef scr_seq_0141_053
scrdef scr_seq_0141_054
scrdef scr_seq_0141_055
scrdef scr_seq_0141_056
scrdef scr_seq_0141_057
scrdef scr_seq_0141_058
scrdef scr_seq_0141_059
scrdef scr_seq_0141_060
scrdef scr_seq_0141_061
scrdef scr_seq_0141_062
scrdef scr_seq_0141_063
scrdef scr_seq_0141_064
scrdef scr_seq_0141_065
scrdef scr_seq_0141_066
scrdef scr_seq_0141_067
scrdef scr_seq_0141_068
scrdef scr_seq_0141_069
scrdef scr_seq_0141_070
scrdef scr_seq_0141_071
scrdef scr_seq_0141_072
scrdef scr_seq_0141_073
scrdef scr_seq_0141_074
scrdef scr_seq_0141_075
scrdef scr_seq_0141_076
scrdef scr_seq_0141_077
scrdef scr_seq_0141_078
scrdef scr_seq_0141_079
scrdef scr_seq_0141_080
scrdef scr_seq_0141_081
scrdef scr_seq_0141_082
scrdef scr_seq_0141_083
scrdef scr_seq_0141_084
scrdef scr_seq_0141_085
scrdef scr_seq_0141_086
scrdef scr_seq_0141_087
scrdef scr_seq_0141_088
scrdef scr_seq_0141_089
scrdef scr_seq_0141_090
scrdef scr_seq_0141_091
scrdef scr_seq_0141_092
scrdef scr_seq_0141_093
scrdef scr_seq_0141_094
scrdef scr_seq_0141_095
scrdef scr_seq_0141_096
scrdef scr_seq_0141_097
scrdef scr_seq_0141_098
scrdef scr_seq_0141_099
scrdef scr_seq_0141_100
scrdef scr_seq_0141_101
scrdef scr_seq_0141_102
scrdef scr_seq_0141_103
scrdef scr_seq_0141_104
scrdef scr_seq_0141_105
scrdef scr_seq_0141_106
scrdef scr_seq_0141_107
scrdef scr_seq_0141_108
scrdef scr_seq_0141_109
scrdef scr_seq_0141_110
scrdef scr_seq_0141_111
scrdef scr_seq_0141_112
scrdef scr_seq_0141_113
scrdef scr_seq_0141_114
scrdef scr_seq_0141_115
scrdef scr_seq_0141_116
scrdef scr_seq_0141_117
scrdef scr_seq_0141_118
scrdef scr_seq_0141_119
scrdef scr_seq_0141_120
scrdef scr_seq_0141_121
scrdef scr_seq_0141_122
scrdef scr_seq_0141_123
scrdef scr_seq_0141_124
scrdef scr_seq_0141_125
scrdef scr_seq_0141_126
scrdef scr_seq_0141_127
scrdef scr_seq_0141_128
scrdef scr_seq_0141_129
scrdef scr_seq_0141_130
scrdef scr_seq_0141_131
scrdef scr_seq_0141_132
scrdef scr_seq_0141_133
scrdef scr_seq_0141_134
scrdef scr_seq_0141_135
scrdef scr_seq_0141_136
scrdef scr_seq_0141_137
scrdef scr_seq_0141_138
scrdef scr_seq_0141_139
scrdef scr_seq_0141_140
scrdef scr_seq_0141_141
scrdef scr_seq_0141_142
scrdef scr_seq_0141_143
scrdef scr_seq_0141_144
scrdef scr_seq_0141_145
scrdef scr_seq_0141_146
scrdef scr_seq_0141_147
scrdef scr_seq_0141_148
scrdef scr_seq_0141_149
scrdef scr_seq_0141_150
scrdef scr_seq_0141_151
scrdef scr_seq_0141_152
scrdef scr_seq_0141_153
scrdef scr_seq_0141_154
scrdef scr_seq_0141_155
scrdef scr_seq_0141_156
scrdef scr_seq_0141_157
scrdef scr_seq_0141_158
scrdef scr_seq_0141_159
scrdef scr_seq_0141_160
scrdef scr_seq_0141_161
scrdef scr_seq_0141_162
scrdef scr_seq_0141_163
scrdef scr_seq_0141_164
scrdef scr_seq_0141_165
scrdef scr_seq_0141_166
scrdef scr_seq_0141_167
scrdef scr_seq_0141_168
scrdef scr_seq_0141_169
scrdef scr_seq_0141_170
scrdef scr_seq_0141_171
scrdef scr_seq_0141_172
scrdef scr_seq_0141_173
scrdef scr_seq_0141_174
scrdef scr_seq_0141_175
scrdef scr_seq_0141_176
scrdef scr_seq_0141_177
scrdef scr_seq_0141_178
scrdef scr_seq_0141_179
scrdef scr_seq_0141_180
scrdef scr_seq_0141_181
scrdef scr_seq_0141_182
scrdef scr_seq_0141_183
scrdef scr_seq_0141_184
scrdef scr_seq_0141_185
scrdef scr_seq_0141_186
scrdef scr_seq_0141_187
scrdef scr_seq_0141_188
scrdef scr_seq_0141_189
scrdef scr_seq_0141_190
scrdef scr_seq_0141_191
scrdef scr_seq_0141_192
scrdef scr_seq_0141_193
scrdef scr_seq_0141_194
scrdef scr_seq_0141_195
scrdef scr_seq_0141_196
scrdef scr_seq_0141_197
scrdef scr_seq_0141_198
scrdef scr_seq_0141_199
scrdef scr_seq_0141_200
scrdef scr_seq_0141_201
scrdef scr_seq_0141_202
scrdef scr_seq_0141_203
scrdef scr_seq_0141_204
scrdef scr_seq_0141_205
scrdef scr_seq_0141_206
scrdef scr_seq_0141_207
scrdef scr_seq_0141_208
scrdef scr_seq_0141_209
scrdef scr_seq_0141_210
scrdef scr_seq_0141_211
scrdef scr_seq_0141_212
scrdef scr_seq_0141_213
scrdef scr_seq_0141_214
scrdef scr_seq_0141_215
scrdef scr_seq_0141_216
scrdef scr_seq_0141_217
scrdef scr_seq_0141_218
scrdef scr_seq_0141_219
scrdef scr_seq_0141_220
scrdef scr_seq_0141_221
scrdef scr_seq_0141_222
scrdef scr_seq_0141_223
scrdef scr_seq_0141_224
scrdef scr_seq_0141_225
scrdef scr_seq_0141_226
scrdef scr_seq_0141_227
scrdef scr_seq_0141_228
scrdef scr_seq_0141_229
scrdef scr_seq_0141_230
scrdef scr_seq_0141_231
scrdef scr_seq_0141_232
scrdef scr_seq_0141_233
scrdef scr_seq_0141_234
scrdef scr_seq_0141_235
scrdef scr_seq_0141_236
scrdef scr_seq_0141_237
scrdef scr_seq_0141_238
scrdef scr_seq_0141_239
scrdef scr_seq_0141_240
scrdef scr_seq_0141_241
scrdef scr_seq_0141_242
scrdef scr_seq_0141_243
scrdef scr_seq_0141_244
scrdef scr_seq_0141_245
scrdef scr_seq_0141_246
scrdef scr_seq_0141_247
scrdef scr_seq_0141_248
scrdef scr_seq_0141_249
scrdef scr_seq_0141_250
scrdef scr_seq_0141_251
scrdef scr_seq_0141_252
scrdef scr_seq_0141_253
scrdef scr_seq_0141_254
scrdef scr_seq_0141_255
scrdef_end

scr_seq_0141_000:
	//Route 29 East, 1081 //moved to cherrygrove rockclimb
	setvar VAR_SPECIAL_x8008, ITEM_PINSIRITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_001:
	//Route 30 middle, 1056 //moved to cherrygrove pond
	setvar VAR_SPECIAL_x8008, ITEM_LOPUNNITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_002:
	//Route 30 south, 1088
	setvar VAR_SPECIAL_x8008, ITEM_ESCAPE_ROPE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_003:
	//Route 31 east, 1057
	setvar VAR_SPECIAL_x8008, 17
	setvar VAR_SPECIAL_x8009, 50
	goto scr_seq_0141_255

scr_seq_0141_004:
	//Route 31 south, 1058
	setvar VAR_SPECIAL_x8008, 4
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_005:
	//Violet east, 1059
	setvar VAR_SPECIAL_x8008, ITEM_AUDINITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_006:
	//Violet west, 1060
	setvar VAR_SPECIAL_x8008, ITEM_PIDGEOTITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_007:
	//sprout tower 1F, 1061
	setvar VAR_SPECIAL_x8008, ITEM_QUICK_CLAW
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_008:
	//sprout tower 2F, 1062
	setvar VAR_SPECIAL_x8008, ITEM_EVERSTONE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_009:
	//sprout tower 3F south, 1063
	setvar VAR_SPECIAL_x8008, 17
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_010:
	//sprout tower 3F north, 1064
	setvar VAR_SPECIAL_x8008, ITEM_SUPER_POTION
	setvar VAR_SPECIAL_x8009, 50
	goto scr_seq_0141_255

scr_seq_0141_011:
	//Ruins of Alph, East, 1146
	setvar VAR_SPECIAL_x8008, ITEM_MIRACLE_SEED
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_012:
	//Ruins of Alph, West, 1147
	setvar VAR_SPECIAL_x8008, 25
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_013:
	setvar VAR_SPECIAL_x8008, 36
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_014:
	setvar VAR_SPECIAL_x8008, 34
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_015:
	setvar VAR_SPECIAL_x8008, 155
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_016:
	setvar VAR_SPECIAL_x8008, 151
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_017:
	setvar VAR_SPECIAL_x8008, 36
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_018:
	setvar VAR_SPECIAL_x8008, 35
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_019:
	setvar VAR_SPECIAL_x8008, 158
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_020:
	setvar VAR_SPECIAL_x8008, 81
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_021:
	setvar VAR_SPECIAL_x8008, 90
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_022:
	setvar VAR_SPECIAL_x8008, 91
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_023:
	setvar VAR_SPECIAL_x8008, 154
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_024:
	setvar VAR_SPECIAL_x8008, 243
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_025:
	setvar VAR_SPECIAL_x8008, 37
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_026:
	setvar VAR_SPECIAL_x8008, 249
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_027:
	setvar VAR_SPECIAL_x8008, 270
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_028:
	setvar VAR_SPECIAL_x8008, 154
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_029:
	// Route 32 north, 1065
	setvar VAR_SPECIAL_x8008, ITEM_GREAT_BALL
	setvar VAR_SPECIAL_x8009, 50
	goto scr_seq_0141_255

scr_seq_0141_030:
	// Route 32 central, 1066
	setvar VAR_SPECIAL_x8008, 3
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_031:
	// Route 32 central, west, 1273
	setvar VAR_SPECIAL_x8008, ITEM_TM087
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_032:
	// Route 32 south, 1239
	setvar VAR_SPECIAL_x8008, ITEM_POISON_BARB
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_033:
	//Union CAVE 1F north, 1067
	setvar VAR_SPECIAL_x8008, ITEM_WIDE_LENS
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_034:
	//Union CAVE 1F east, 1068
	setvar VAR_SPECIAL_x8008, ITEM_MUSCLE_BAND
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_035:
	//Union CAVE 1F west, 1069
	setvar VAR_SPECIAL_x8008, 17
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_036:
	//Union CAVE 1F south, 1070
	setvar VAR_SPECIAL_x8008, ITEM_WISE_GLASSES
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_037:
	//Union CAVE B1F north, 1071, //moved to require Surf
	setvar VAR_SPECIAL_x8008, ITEM_AGGRONITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_038:
	//Union CAVE B1F west, 1072
	setvar VAR_SPECIAL_x8008, ITEM_TM039
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_039:
	//Union CAVE B2F north, 1082
	setvar VAR_SPECIAL_x8008, ITEM_ALTARIANITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_040:
	//Union CAVE B2F south, 1083
	setvar VAR_SPECIAL_x8008, ITEM_ABSOLITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_041:
	//slowpoke well B1F, central, 1075
	setvar VAR_SPECIAL_x8008, ITEM_SILK_SCARF
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_042:
	//slowpoke well B2F, central, 1076
	setvar VAR_SPECIAL_x8008, ITEM_TM012
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_043:
	//ilex forest south, 1077
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_044:
	//ilex forest central, 1084
	setvar VAR_SPECIAL_x8008, ITEM_SILVER_POWDER
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_045:
	//ilex forest north, 1085 // antidode, moved to south east
	setvar VAR_SPECIAL_x8008, ITEM_TM047
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_046:
	//ilex forest north east, 1086 //Ether
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_047:
	//route 34 south, surf, 1087
	setvar VAR_SPECIAL_x8008, ITEM_BLACK_BELT
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_048:
	//route 34 north, 1274
	setvar VAR_SPECIAL_x8008, ITEM_TM009
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_049:
	//Goldenrod rocket basement central, 1078
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_050:
	//Goldenrod rocket basement south, 1079
	setvar VAR_SPECIAL_x8008, ITEM_AMULET_COIN
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_051:
	//Goldenrod rocket basement north west, 1094
	setvar VAR_SPECIAL_x8008, ITEM_GOLURKITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_052:
	//goldenrod Department Store basement, north west, 1090
	setvar VAR_SPECIAL_x8008, ITEM_PROTECTIVE_PADS
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_053:
	//goldenrod Department Store basement, north east, 1091
	setvar VAR_SPECIAL_x8008, ITEM_MASTER_BALL
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_054:
	//goldenrod Department Store basement, south, 1092
	setvar VAR_SPECIAL_x8008, ITEM_SOFT_SAND
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_055:
	//goldenrod Department Store basement, south east, 1093
	setvar VAR_SPECIAL_x8008, ITEM_TM017
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_056:
	//goldenrod rocket labyrinth, north, 1095
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_057:
	//goldenrod rocket labyrinth, south, 1096
	setvar VAR_SPECIAL_x8008, ITEM_TM076
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_058:
	setvar VAR_SPECIAL_x8008, 444
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_059:
	setvar VAR_SPECIAL_x8008, 405
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_060:
	//radio tower 4F, 1089
	setvar VAR_SPECIAL_x8008, ITEM_ABILITY_CAPSULE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_061:
	//route 35 north, 1097
	setvar VAR_SPECIAL_x8008, 393
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_062:
	//route 35 south, 1275
	setvar VAR_SPECIAL_x8008, 22
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_063:
	//national park east, 1144
	setvar VAR_SPECIAL_x8008, ITEM_TM028
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_064:
	//national park west, 1145
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_065:
	//national park north east, rockclimb, 1286
	setvar VAR_SPECIAL_x8008, ITEM_HERACRONITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_066:
	//route 36 central, 1276
	setvar VAR_SPECIAL_x8008, ITEM_BIG_ROOT
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_067:
	//burned tower 1F north, 1291 //weather ball
	setvar VAR_SPECIAL_x8008, ITEM_TM016
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_068:
	//burned tower 1F south, 1073
	setvar VAR_SPECIAL_x8008, ITEM_SHELL_BELL
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_069:
	//burned tower 2F north, 1074
	setvar VAR_SPECIAL_x8008, ITEM_TM018
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_070:
	// bell tower 3, flag 1148, full heal  -> lake of rage
	setvar VAR_SPECIAL_x8008, ITEM_FLYING_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_071:
	// bell tower 4, flag 1149, escape rope  -> lake of rage
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_072:
	// bell tower 4, flag 1150, ultra ball -> lake of rage
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_073:
	// bell tower 4, flag 1151, pp up -> route 35
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_074:
	// bell tower 5, flag 1152, candy
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_075:
	// bell tower 6, flag 1153, max potion -> route 27
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_076:
	// bell tower 6, flag 1154, full heal -> route 27
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_077:
	// bell tower 7, flag 1155, max revive -> route 26
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_078:
	// bell tower 8, flag 1156, full restore  -> route 28
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_079:
	// bell tower 8, flag 1157, max elixier -> silver entrance
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_080:
	// bell tower 8, flag 1158, nugget -> indigo entrance
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_081:
	// bell tower 9, flag 1159, hp up -> union cave 2bf
	setvar VAR_SPECIAL_x8008, ITEM_ROCK_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_082:
	//route 38 east, 1277
	setvar VAR_SPECIAL_x8008, ITEM_ZOOM_LENS
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_083:
	//route 38 west, rockclimb, 1278
	setvar VAR_SPECIAL_x8008, ITEM_PIXIE_PLATE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_084:
	//route 39 farm, 1279
	setvar VAR_SPECIAL_x8008, ITEM_TM004
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_085:
	//olivine city east, surf, 1310
	setvar VAR_SPECIAL_x8008, ITEM_AMPHAROSITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_086:
	//light tower 3F outside, 1160
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_087:
	//light tower 4F, 1098
	setvar VAR_SPECIAL_x8008, ITEM_TM037
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_088:
	//light tower 5F, 1099
	setvar VAR_SPECIAL_x8008, ITEM_TM035
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_089:
	//light tower 6F, 1100
	setvar VAR_SPECIAL_x8008, ITEM_TM024
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_090:
	//light tower 7F, 1101
	setvar VAR_SPECIAL_x8008, ITEM_HM03
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_091:
	//route 40, island, 1266
	setvar VAR_SPECIAL_x8008, ITEM_TM051
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_092:
	// Whirls Islands, Northeast island entrance, 1161 //ITEM_ULTRA_BALL
	setvar VAR_SPECIAL_x8008, ITEM_FERALIGITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_093:
	// Whirls Islands, Southwest island entrance, 1162
	setvar VAR_SPECIAL_x8008, ITEM_LEFTOVERS
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_094:
	// Whirls Islands B1F, South central, 1163
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_095:
	// Whirls Islands B1F, Southwest, 1164
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_096:
	// Whirls Islands B1F, Northwest, 1165 //ITEM_FULL_RESTORE
	setvar VAR_SPECIAL_x8008, ITEM_MAWILITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_097:
	// Whirls Islands B1F, North central, 1166
	setvar VAR_SPECIAL_x8008, ITEM_PYROARITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_098:
	// Whirls Islands B1F, Southeast, 1167
	setvar VAR_SPECIAL_x8008, ITEM_SWAMPERTITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_099:
	// Whirls Islands B2F, north, 1168
	setvar VAR_SPECIAL_x8008, ITEM_SKARMORITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_100:
	// Whirls Islands B2F, central, 1169 // full restore
	setvar VAR_SPECIAL_x8008, ITEM_TM079
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_101:
	// Whirls Islands B2F, south, 1170 //max elixier
	setvar VAR_SPECIAL_x8008, ITEM_TM077
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_102:
	// Whirls Islands B3F, ledge, 1171
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_103:
	//route 47 central south, 1267 //facade
	setvar VAR_SPECIAL_x8008, ITEM_TM042
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_104:
	//route 47 central north, 1281
	setvar VAR_SPECIAL_x8008, ITEM_TM020
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_105:
	//route 47 west, rockclimb, 1282
	setvar VAR_SPECIAL_x8008, ITEM_DRAGON_FANG
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_106:
	//route 47 north west, waterfall, 1283
	setvar VAR_SPECIAL_x8008, 69
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_107:	
	//route 48, 1284
	setvar VAR_SPECIAL_x8008, ITEM_TM029
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_108:
	//route 42, central, 1172 
	setvar VAR_SPECIAL_x8008, ITEM_TM006
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_109:
	//route 42, central, rockclimb, 1193
	setvar VAR_SPECIAL_x8008, ITEM_TM044
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_110:
	//route 42, west, 1285
	setvar VAR_SPECIAL_x8008, ITEM_TM061
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_111:
	// mortar 1F entrance, west, 1173 //ether
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_112:
	// mortar 1F entrance, east, 1174 //revive
	setvar VAR_SPECIAL_x8008, ITEM_SCOLIPITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_113:
	// mortar 1F back, central, strength, 1175 //escape rope
	setvar VAR_SPECIAL_x8008, ITEM_TM033
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_114:
	// mortar 1F back, north, strength, 1176 //nugget
	setvar VAR_SPECIAL_x8008, ITEM_TM050
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_115:
	// mortar 1F back, north, waterfall, 1177 //iron ball
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_116:
	// mortar 1F back, central, strength, 1178 //max potion
	setvar VAR_SPECIAL_x8008, ITEM_CELL_BATTERY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_117:
	// mortar 1F back, north, waterfall, 1179 //iron -> moved to central area
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_118:
	// mortar 1F back, north west, waterfall, 1180 //max revive
	setvar VAR_SPECIAL_x8008, ITEM_STEEL_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_119:
	// mortar 1F back, west, strength, 1181 //ultra ball
	setvar VAR_SPECIAL_x8008, ITEM_THROAT_SPRAY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_120:
	// mortar 1F back, east, rock climb, 1194//full incense
	setvar VAR_SPECIAL_x8008, ITEM_TM032
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_121:
	// mortar 1F back, east, rock climb, 1195//protector
	setvar VAR_SPECIAL_x8008, ITEM_SHED_SHELL
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_122:
	// mortar 2F, south west, waterfall, 1182 //Rare Candy
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_123:
	// mortar 2F, east, waterfall, 1183 //max potion -> union cave
	setvar VAR_SPECIAL_x8008, ITEM_GRASS_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_124:
	// mortar 2F, west, waterfall, 1184 //TM40 -> slowpoke well
	setvar VAR_SPECIAL_x8008, ITEM_PSYCHIC_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_125:
	// mortar 2F, north west, waterfall, 1185 //elixier -> burned twoer
	setvar VAR_SPECIAL_x8008, ITEM_DARK_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_126:
	// mortar 2F, north, waterfall, 1186 //dragon scale -> burned twoer
	setvar VAR_SPECIAL_x8008, ITEM_FIGHTING_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_127:
	// mortar 2F, north east, waterfall, 1187 //escape rope
	setvar VAR_SPECIAL_x8008, ITEM_BUG_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_128:
	// mortar 3F, south west, surf, 1188 //carbos
	setvar VAR_SPECIAL_x8008, ITEM_TM062
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_129:
	// mortar 3F, central, surf, 1189 //pp up
	setvar VAR_SPECIAL_x8008, ITEM_TM049
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_130:
	// mortar 3F, east, surf, 1190 //full restore -> hideout
	setvar VAR_SPECIAL_x8008, ITEM_POISON_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_131:
	// mortar 3F, north east, surf, 1191 //max ether -> hideout
	setvar VAR_SPECIAL_x8008, ITEM_ELECTRIC_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_132:
	// mortar 3F, north, surf, 1192 //hyperpotion //moved to the area only accesiable with waterfall
	setvar VAR_SPECIAL_x8008, ITEM_HAWLUCHANITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_133:
	// TR HQ B1F, north east, 1102 // hyper potion //moved to generator room in B2F
	setvar VAR_SPECIAL_x8008, ITEM_CHESNAUGHTITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_134:
	// TR HQ B1F, central, 1103 // guards spec
	setvar VAR_SPECIAL_x8008, ITEM_TM003
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_135:
	// TR HQ B1F, south, 1104 // nugget
	setvar VAR_SPECIAL_x8008, ITEM_GHOST_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_136:
	// TR HQ B2F, central, 1105 // tm46
	setvar VAR_SPECIAL_x8008, ITEM_TM046
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_137:
	// TR HQ B3F, north west, 1106 //TM049
	setvar VAR_SPECIAL_x8008, ITEM_TM002
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_138:
	// TR HQ B3F, east, 1107 //full heal
	setvar VAR_SPECIAL_x8008, ITEM_EMBOARITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_139:
	// TR HQ B3F, west, left, 1108 // protein
	setvar VAR_SPECIAL_x8008, ITEM_EJECT_BUTTON
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_140:
	// TR HQ B3F, west, right, 1109 // X sp atck
	setvar VAR_SPECIAL_x8008, ITEM_DRAMPANITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_141:
	// TR HQ B3F, central petrel room, 1196 // ultra ball
	setvar VAR_SPECIAL_x8008, ITEM_TM058
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_142:
	//route 43, central, 1198
	setvar VAR_SPECIAL_x8008, ITEM_TM036
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255
	
scr_seq_0141_143:
	//lake of rage, north west, 1288
	setvar VAR_SPECIAL_x8008, ITEM_CRABOMINITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_144:
	//lake of rage, north east, 1289
	setvar VAR_SPECIAL_x8008, ITEM_NORMAL_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_145:
	//lake of rage, west, 1290
	setvar VAR_SPECIAL_x8008, ITEM_ROOM_SERVICE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_146:
	//route 44, west, 1201 // max repel
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_147:
	//route 44, central, surf, 1202
	setvar VAR_SPECIAL_x8008, ITEM_RED_CARD
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_148:
	//route 44, north east, 1203 max revive
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_149:
	//ice path 1f, central, 1111 tm waterfall
	setvar VAR_SPECIAL_x8008, 426
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_150:
	//ice path 1f, central west, 1204 protein
	setvar VAR_SPECIAL_x8008, ITEM_COVERT_CLOAK
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_151:
	//ice path 1f, central north, 1205 pp up
	setvar VAR_SPECIAL_x8008, ITEM_EXPERT_BELT
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_152:
	//ice path B2f, central, 1206 full heal
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_153:
	//ice path B2f, west, 1207 full potion -> whirl
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_154:
	//ice path B3f, central, 1208 never melt ice
	setvar VAR_SPECIAL_x8008, ITEM_TM074
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_155:
	//ice path B2f, central, 1110 tm 72
	setvar VAR_SPECIAL_x8008, ITEM_TM072
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_156:
	//ice path 1f, central, 1209 iron
	setvar VAR_SPECIAL_x8008, ITEM_LOADED_DICE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_157:
	//dragon den, north east, 1210 calcium
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_158:
	//dragon den, north east, 1211 max exlixier
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_159:
	//dragon den, east, whirlpool, 1112 dragon fang
	setvar VAR_SPECIAL_x8008, ITEM_CHARIZARDITE_X
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_160:
	//route 45 north west, 1212 elixier
	setvar VAR_SPECIAL_x8008, ITEM_AIR_BALLOON
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_161:
	//route 45 north east, 1213 max potion
	setvar VAR_SPECIAL_x8008, ITEM_WEAKNESS_POLICY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_162:
	//route 45 central west, 1214 full heal
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_163:
	//route 45 south aest, 1215 nugget
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_164:
	//Route 45 south, rockclimb, 1216 revive
	setvar VAR_SPECIAL_x8008, ITEM_SCIZORITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_165:
	//Route 46 west, 1217
	setvar VAR_SPECIAL_x8008, ITEM_VENUSAURITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_166:
	//dark cave 45side, west, 1113 tm54
	setvar VAR_SPECIAL_x8008, 381
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_167:
	//dark cave 45side, east, 1114
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_168:
	//Dark Cave R31 west, 1218 // potion
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_169:
	//Dark Cave east, 1219
	setvar VAR_SPECIAL_x8008, 25
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_170:
	//Dark Cave south, 1220
	setvar VAR_SPECIAL_x8008, 27
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_171:
	//Dark Cave south, 1221
	setvar VAR_SPECIAL_x8008, ITEM_AERODACTYLITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_172:
	//Dark Cave R31 west, surf, 1292
	setvar VAR_SPECIAL_x8008, ITEM_BEEDRILLITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_173:
	// Tohjo Falls, 1116 //moon stone
	setvar VAR_SPECIAL_x8008, ITEM_EJECT_PACK
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_174:
	// Route 27 west, 1117 //candy
	setvar VAR_SPECIAL_x8008, ITEM_TM026
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_175:
	// Route 27 middle, 1118, whirlpool //tm002
	setvar VAR_SPECIAL_x8008, ITEM_CHANDELURITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_176:
	// Route 27 east, 1293 //destiny knot
	setvar VAR_SPECIAL_x8008, ITEM_BOOSTER_ENERGY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_177:
	// Route 26 north, 1115 //max elixier
	setvar VAR_SPECIAL_x8008, ITEM_ALAKAZITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_178:
	// Victory road 1F, north, 1119 //max revive
	setvar VAR_SPECIAL_x8008, ITEM_ROCKY_HELMET
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_179:
	// Victory road 1F, central, 1120 //full heal
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_180:
	// Victory road 1F, east, 1121 //potion
	setvar VAR_SPECIAL_x8008, ITEM_GENGARITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_181:
	// Victory road 2F, north west, 1122 //tm26
	setvar VAR_SPECIAL_x8008, ITEM_NUGGET //ITEM_DRAGALGITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_182:
	// Victory road 2F, south, 1123 //hp up
	setvar VAR_SPECIAL_x8008, ITEM_BANETTITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_183:
	// Victory road 2F, Northeast, 1124 //full restore
	setvar VAR_SPECIAL_x8008, ITEM_EELEKTROSSITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_184:
	// Victory road 3F, north rocksmash, 1125 //ultra ball  //moved to R28
	setvar VAR_SPECIAL_x8008, ITEM_EXCADRITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_185:
	// Victory road 3F, central rocksmash, 1126 //tm79
	setvar VAR_SPECIAL_x8008, ITEM_FOCUS_SASH
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_186:
	// Victory road 3F, north west, 1125 //rare candy
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_187:
	//Vermilion City, west, 1294
	setvar VAR_SPECIAL_x8008, ITEM_POWER_HERB
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_188:
	//Vermilion City, east, reachable from Route 11, 1295 // moved to SS aqua
	setvar VAR_SPECIAL_x8008, ITEM_ELECTRIC_SEED
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_189:
	setvar VAR_SPECIAL_x8008, 53
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_190:
	setvar VAR_SPECIAL_x8008, 315
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_191:
	//route 6, 1299 //moved to other corner on same route
	setvar VAR_SPECIAL_x8008, ITEM_TM022
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_192:
	setvar VAR_SPECIAL_x8008, 368
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_193:
	setvar VAR_SPECIAL_x8008, 396
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_194:
	//rock tunnel, west, 1222, elixier -> hideout
	setvar VAR_SPECIAL_x8008, ITEM_ICE_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_195:
	//rock tunnel, west, 1223, tm56 -> hideout
	setvar VAR_SPECIAL_x8008, ITEM_DRAGON_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_196:
	//rock tunnel, west, 1224, tm56 -> hideout
	setvar VAR_SPECIAL_x8008, ITEM_FAIRY_GEM
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_197:
	setvar VAR_SPECIAL_x8008, 51
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_198:
	setvar VAR_SPECIAL_x8008, 28
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_199:
	setvar VAR_SPECIAL_x8008, 110
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_200:
	setvar VAR_SPECIAL_x8008, 418
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_201:
	//route 9, 1302, full restore -> moved to route 42 
	setvar VAR_SPECIAL_x8008, ITEM_UTILITY_UMBRELLA
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_202:
	setvar VAR_SPECIAL_x8008, 269
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_203:
	setvar VAR_SPECIAL_x8008, 24
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_204:
	//route 24, east, cut, 1227 //cut removed
	setvar VAR_SPECIAL_x8008, ITEM_HEART_SCALE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_205:
	setvar VAR_SPECIAL_x8008, 219
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_206:
	setvar VAR_SPECIAL_x8008, 394
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_207:
	// Route 12, North, 1228 // moved to SS Aqua
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_208:
	// Route 12, Central, 1229 // moved to SS Aqua
	setvar VAR_SPECIAL_x8008, ITEM_GRASSY_SEED
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_209:
	//route 15, west, 1230 // moved to SS Aqua
	setvar VAR_SPECIAL_x8008, ITEM_MISTY_SEED
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_210:
	//route 15, central, 1306 // moved to SS Aqua
	setvar VAR_SPECIAL_x8008, ITEM_PSYCHIC_SEED
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_211:
	// route 11, west, 1307, //tm086 moved to route 26 house
	setvar VAR_SPECIAL_x8008, ITEM_RAICHUNITE_Y
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_212:
	setvar VAR_SPECIAL_x8008, 48
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_213:
	setvar VAR_SPECIAL_x8008, 40
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_214:
	setvar VAR_SPECIAL_x8008, 56
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_215:
	setvar VAR_SPECIAL_x8008, 65
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_216:
	setvar VAR_SPECIAL_x8008, 85
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_217:
	setvar VAR_SPECIAL_x8008, 404
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_218:
	setvar VAR_SPECIAL_x8008, 267
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_219:
	//route 3, 1309 BIG_ROOT //moved to burned tower
	setvar VAR_SPECIAL_x8008, ITEM_TM067
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_220:
	//route 4, south, 1240
	setvar VAR_SPECIAL_x8008, ITEM_TM075
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_221:
	setvar VAR_SPECIAL_x8008, 323
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_222:
	setvar VAR_SPECIAL_x8008, 20
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_223:
	setvar VAR_SPECIAL_x8008, 286
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_224:
	setvar VAR_SPECIAL_x8008, 84
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_225:
	setvar VAR_SPECIAL_x8008, 28
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_226:
	setvar VAR_SPECIAL_x8008, 89
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_227:
	setvar VAR_SPECIAL_x8008, 2
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_228:
	setvar VAR_SPECIAL_x8008, 340
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_229:
	// route 19, 1199, TM55  -> moved to Route 25 
	setvar VAR_SPECIAL_x8008, ITEM_CAMERUPTITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_230:
	//route 28, east, 1280, //tm35
	setvar VAR_SPECIAL_x8008, ITEM_ABILITY_CAPSULE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_231:
	//Mt silver entry, west, 1231 //reaper cloth
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_232:
	//Mt silver 1F northeast, 1241, //full restore
	setvar VAR_SPECIAL_x8008, ITEM_MASTER_BALL
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_233:
	//Mt silver snowy outside, east, 1242, //full insence
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_234:
	//Mt silver  snowy outside, west, 1243, //dawn stone
	setvar VAR_SPECIAL_x8008, ITEM_RARE_CANDY
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_235:
	//Mt silver  outside, west, 1244, //escape rope
	setvar VAR_SPECIAL_x8008, ITEM_ABILITY_CAPSULE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_236:
	//Mt silver  outside, west, 1245, //tm76
	setvar VAR_SPECIAL_x8008, ITEM_TM090 //protect
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_237:
	//Mt silver  1f small cave, 1246, //expert belt
	setvar VAR_SPECIAL_x8008, ITEM_TM089
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_238:
	//Mt silver  2f, west, 1247, //max elixier
	setvar VAR_SPECIAL_x8008, ITEM_LUCARIONITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_239:
	//Mt silver  2f, west, 1248, //calcium
	setvar VAR_SPECIAL_x8008, ITEM_BLAZIKENITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_240:
	//Mt silver  2f, west, 1249, //protein
	setvar VAR_SPECIAL_x8008, ITEM_SCEPTILITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_241:
	//Mt silver  2f, west, 1250, //max revive
	setvar VAR_SPECIAL_x8008, ITEM_STARMINITE
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_242:
	setvar VAR_SPECIAL_x8008, 41
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_243:
	setvar VAR_SPECIAL_x8008, 23
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_244:
	setvar VAR_SPECIAL_x8008, 92
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_245:
	setvar VAR_SPECIAL_x8008, 254
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_246:
	setvar VAR_SPECIAL_x8008, 51
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_247:
	setvar VAR_SPECIAL_x8008, 2
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_248:
	setvar VAR_SPECIAL_x8008, 351
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_249:
	setvar VAR_SPECIAL_x8008, 314
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_250:
	setvar VAR_SPECIAL_x8008, 29
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_251:
	setvar VAR_SPECIAL_x8008, 2
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_252:
	setvar VAR_SPECIAL_x8008, 108
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_253:
	setvar VAR_SPECIAL_x8008, 322
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_254:
	setvar VAR_SPECIAL_x8008, 281
	setvar VAR_SPECIAL_x8009, 1
	goto scr_seq_0141_255

scr_seq_0141_255:
	play_se SEQ_SE_DP_SELECT
	lockall
	faceplayer
	wait_se SEQ_SE_DP_SELECT
	copyvar VAR_SPECIAL_x8004, VAR_SPECIAL_x8008
	copyvar VAR_SPECIAL_x8005, VAR_SPECIAL_x8009
	hasspaceforitem VAR_SPECIAL_x8004, VAR_SPECIAL_x8005, VAR_SPECIAL_RESULT
	compare VAR_SPECIAL_RESULT, 1
	goto_if_eq _1830
	compare VAR_SPECIAL_RESULT, 0
	goto_if_eq _19B8
	end

_182A:
	closemsg
	releaseall
	end

_1830:
	callstd std_hidden_item_fanfare
	hide_person VAR_SPECIAL_LAST_TALKED
	giveitem VAR_SPECIAL_x8004, VAR_SPECIAL_x8005, VAR_SPECIAL_RESULT
	itemistmorhm VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	compare VAR_SPECIAL_RESULT, 1
	goto_if_eq _198D
	compare VAR_SPECIAL_RESULT, 0
	goto_if_eq _19A5
	end

_1862:
	wait_fanfare
	buffer_players_name 0
	buffer_item_name 1, VAR_SPECIAL_x8004
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	switch VAR_SPECIAL_RESULT
	case 7, _18F5
	case 0, _18E2
	case 4, _1941
	case 1, _192E
	case 2, _1954
	case 6, _1967
	case 5, _191B
	case 3, _1908
	end

_18E2:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_18F5:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_1908:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_191B:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_192E:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_1941:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_1954:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_1967:
	getitempocket VAR_SPECIAL_x8004, VAR_SPECIAL_RESULT
	buffer_pocket_name 2, VAR_SPECIAL_RESULT
	goto _197A

_197A:
	npc_msg 9
	wait_button_or_walk_away
	setvar VAR_SPECIAL_RESULT, 1
	goto _182A

_198D:
	buffer_players_name 0
	buffer_item_name_indef 1, VAR_SPECIAL_x8004
	buffer_tmhm_move_name 2, VAR_SPECIAL_x8004
	npc_msg 6
	goto _1862

_19A5:
	buffer_players_name 0
	buffer_item_name_indef 1, VAR_SPECIAL_x8004
	npc_msg 3
	goto _1862

_19B8:
	buffer_item_name 0, VAR_SPECIAL_x8004
	npc_msg 4
	wait_button_or_walk_away
	setvar VAR_SPECIAL_RESULT, 0
	goto _182A

	.balign 4

