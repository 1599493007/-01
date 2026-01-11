#include "Test.h"
#include "GameOutPut.h"
#include "GameInput.h"
void CTest::Init()
{
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	m_AMax = 31;
	m_Ani = new CAni[m_AMax];

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_idle\\idle_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_idle%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_idle0", "kirby_idle0", 0, 0, 80,72, 0x00FF00);
	op->AddPic("kirby_idle1", "kirby_idle1", 0, 0, 80,72, 0x00FF00);
	m_Ani[0].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[0].AddFrame("kirby_idle1", 0, -35, 4);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_idle\\idle_xp_0%d.bmp", i);
		sprintf_s(str2, 128, "idle_xp%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("idle_xp0", "idle_xp0", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("idle_xp1", "idle_xp1", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("idle_xp2", "idle_xp2", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("idle_xp3", "idle_xp3", 0, 0, 80, 72, 0x00FF00);
	m_Ani[1].AddFrame("idle_xp0", 0, -31, 4);
	m_Ani[1].AddFrame("idle_xp1", 0, -31, 4);
	m_Ani[1].AddFrame("idle_xp2", 0, -31, 4);
	m_Ani[1].AddFrame("idle_xp3", 0, -31, 4);


	for (int i = 0; i < 10; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_walk\\walk_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_walk%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_walk0", "kirby_walk0", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("kirby_walk1", "kirby_walk1", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_walk2", "kirby_walk2", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("kirby_walk3", "kirby_walk3", 0, 0, 68, 68, 0x00FF00);
	op->AddPic("kirby_walk4", "kirby_walk4", 0, 0, 68, 72, 0x00FF00);
	op->AddPic("kirby_walk5", "kirby_walk5", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("kirby_walk6", "kirby_walk6", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_walk7", "kirby_walk7", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("kirby_walk8", "kirby_walk8", 0, 0, 76, 68, 0x00FF00);
	op->AddPic("kirby_walk9", "kirby_walk9", 0, 0, 80, 72, 0x00FF00);
	m_Ani[2].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[2].AddFrame("kirby_walk0", -6, -37, 4);
	m_Ani[2].AddFrame("kirby_walk1", 0, -35, 4);
	m_Ani[2].AddFrame("kirby_walk2", 0, -31, 4);
	m_Ani[2].AddFrame("kirby_walk3", 0, -34, 4);
	m_Ani[2].AddFrame("kirby_walk4", 0, -35, 4);
	m_Ani[2].AddFrame("kirby_walk5", 0, -37, 4);
	m_Ani[2].AddFrame("kirby_walk6", 0, -35, 4);
	m_Ani[2].AddFrame("kirby_walk7", 0, -32, 4);
	m_Ani[2].AddFrame("kirby_walk8", 0, -34, 4);
	m_Ani[2].AddFrame("kirby_walk9", 0, -35, 4);

	op->AddBmp("pic\\kirby\\kirby_walk\\wall.bmp", "kirby_wall");
	op->AddPic("kirby_wall", "kirby_wall", 0, 0, 36, 76, 0x00FF00);
	m_Ani[2].AddFrame("kirby_wall", 0, -37, 4);

	for (int i = 0; i < 9; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_jump\\jump_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_jump%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("-kirby_jump0", "-kirby_jump0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("-kirby_jump1", "-kirby_jump1", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("-kirby_jump2", "-kirby_jump2", 0, 0, 88, 79, 0x00FF00);
	op->AddPic("-kirby_jump3", "-kirby_jump3", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("-kirby_jump4", "-kirby_jump4", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("-kirby_jump5", "-kirby_jump5", 0, 0, 88, 71, 0x00FF00);
	op->AddPic("-kirby_jump6", "-kirby_jump6", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("-kirby_jump7", "-kirby_jump7", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("-kirby_jump8", "-kirby_jump8", 0, 0, 80, 76, 0x00FF00);
	m_Ani[3].AddFrame("-kirby_jump0", 0, -43, 4);
	m_Ani[3].AddFrame("-kirby_jump1", -2, -53, 4);
	m_Ani[3].AddFrame("-kirby_jump2", 3, -51, 4);
	m_Ani[3].AddFrame("-kirby_jump3", 3, -50, 4);
	m_Ani[3].AddFrame("-kirby_jump4", -4, -46, 4);
	m_Ani[3].AddFrame("-kirby_jump5", 0, -38, 4);
	m_Ani[3].AddFrame("-kirby_jump6", 0, -35, 4);
	m_Ani[3].AddFrame("-kirby_jump7", -2, -40, 4);
	m_Ani[3].AddFrame("-kirby_jump8", 0, -40, 4);



	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_squat\\squat_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_squat%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirby_squat0", "kirby_squat0", 0, 0, 88, 35, 0x00FF00);
	op->AddPic("kirby_squat1", "kirby_squat1", 0, 0, 88, 35, 0x00FF00);
	op->AddPic("kirby_squat2", "kirby_squat2", 0, 0, 88, 48, 0x00FF00);
	op->AddPic("kirby_squat3", "kirby_squat3", 0, 0, 88, 48, 0x00FF00);
	op->AddPic("kirby_squat4", "kirby_squat4", 0, 0, 88, 48, 0x00FF00);
	op->AddPic("kirby_squat5", "kirby_squat5", 0, 0, 88, 48, 0x00FF00);
	m_Ani[4].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[4].AddFrame("kirby_squat0", 0, -17, 4);
	m_Ani[4].AddFrame("kirby_squat1", 0, -17, 4);
	m_Ani[4].AddFrame("kirby_squat2", 0, -12, 4);
	m_Ani[4].AddFrame("kirby_squat3", 0, -12, 4);
	m_Ani[4].AddFrame("kirby_squat4", 0, -12, 4);
	m_Ani[4].AddFrame("kirby_squat5", 0, -12, 4);


	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_squat\\squat_hit_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_squat_hit%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirby_squat_hit0", "kirby_squat_hit0", 0, 0, 108, 64, 0x00FF00);
	op->AddPic("kirby_squat_hit1", "kirby_squat_hit1", 0, 0, 88, 64, 0x00FF00);
	m_Ani[5].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[5].AddFrame("kirby_squat_hit0", -2, -31, 4);
	m_Ani[5].AddFrame("kirby_squat_hit1", -4, -31, 4);


	for (int i = 0; i < 8; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_run\\run_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_run%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirby_run0", "kirby_run0", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("kirby_run1", "kirby_run1", 0, 0, 72, 76, 0x00FF00);
	op->AddPic("kirby_run2", "kirby_run2", 0, 0, 68, 72, 0x00FF00);
	op->AddPic("kirby_run3", "kirby_run3", 0, 0, 96, 76, 0x00FF00);
	op->AddPic("kirby_run4", "kirby_run4", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("kirby_run5", "kirby_run5", 0, 0, 68, 72, 0x00FF00);
	op->AddPic("kirby_run6", "kirby_run6", 0, 0, 72, 76, 0x00FF00);
	op->AddPic("kirby_run7", "kirby_run7", 0, 0, 88, 80, 0x00FF00);
	m_Ani[6].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[6].AddFrame("kirby_run0", -2, -37, 4);
	m_Ani[6].AddFrame("kirby_run1", 0, -37, 4);
	m_Ani[6].AddFrame("kirby_run2", 2, -35, 4);
	m_Ani[6].AddFrame("kirby_run3", 0, -37, 4);
	m_Ani[6].AddFrame("kirby_run4", -2, -37, 4);
	m_Ani[6].AddFrame("kirby_run5", 2, -36, 4);
	m_Ani[6].AddFrame("kirby_run6", 0, -37, 4);
	m_Ani[6].AddFrame("kirby_run7", -6, -39, 4);


	for (int i = 0; i < 13; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_absorb\\absorb_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_absorb%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_absorb0", "kirby_absorb0", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("kirby_absorb1", "kirby_absorb1", 0, 0, 88, 64, 0x00FF00);
	op->AddPic("kirby_absorb2", "kirby_absorb2", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("kirby_absorb3", "kirby_absorb3", 0, 0, 88, 76, 0x00FF00);
	op->AddPic("kirby_absorb4", "kirby_absorb4", 0, 0, 92, 76, 0x00FF00);
	op->AddPic("kirby_absorb5", "kirby_absorb5", 0, 0, 92, 84, 0x00FF00);
	op->AddPic("kirby_absorb6", "kirby_absorb6", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("kirby_absorb7", "kirby_absorb7", 0, 0, 92, 84, 0x00FF00);
	op->AddPic("kirby_absorb8", "kirby_absorb8", 0, 0, 92, 84, 0x00FF00);
	op->AddPic("kirby_absorb9", "kirby_absorb9", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("kirby_absorb10", "kirby_absorb10", 0, 0, 84, 68, 0x00FF00);
	op->AddPic("kirby_absorb11", "kirby_absorb11", 0, 0, 92, 64, 0x00FF00);
	op->AddPic("kirby_absorb12", "kirby_absorb12", 0, 0, 80, 68, 0x00FF00);
	m_Ani[7].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[7].AddFrame("kirby_absorb0", 0, -35, 4);
	m_Ani[7].AddFrame("kirby_absorb1", 4, -31, 4);
	m_Ani[7].AddFrame("kirby_absorb2", 4, -33, 4);
	m_Ani[7].AddFrame("kirby_absorb3", 4, -37, 4);
	m_Ani[7].AddFrame("kirby_absorb4", 2, -37, 4);
	m_Ani[7].AddFrame("kirby_absorb5", 2, -41, 4);
	m_Ani[7].AddFrame("kirby_absorb6", 4, -43, 4);
	m_Ani[7].AddFrame("kirby_absorb7", 2, -41, 4);
	m_Ani[7].AddFrame("kirby_absorb8", 2, -41, 4);
	m_Ani[7].AddFrame("kirby_absorb9", 4, -43, 4);
	m_Ani[7].AddFrame("kirby_absorb10", 2, -29, 4);
	m_Ani[7].AddFrame("kirby_absorb11", 6, -24, 4);
	m_Ani[7].AddFrame("kirby_absorb12", 0, -33, 4);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_absorb\\TX_0%d.bmp", i);
		sprintf_s(str2, 128, "absorbTX%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("absorbTX0", "absorbTX0", 0, 0, 120, 304, 0x00FF00);
	op->AddPic("absorbTX1", "absorbTX1", 0, 0, 48, 240, 0x00FF00);
	op->AddPic("absorbTX2", "absorbTX2", 0, 0, 69, 176, 0x00FF00);
	op->AddPic("absorbTX3", "absorbTX3", 0, 0, 24, 120, 0x00FF00);
	m_Ani[8].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[8].AddFrame("absorbTX0", 311, -67, 4);
	m_Ani[8].AddFrame("absorbTX1", 206, -62, 4);
	m_Ani[8].AddFrame("absorbTX2", 128, -49, 4);
	m_Ani[8].AddFrame("absorbTX3", 61, -45, 4);

	for (int i = 0; i < 7; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\enemy1\\move_0%d.bmp", i);
		sprintf_s(str2, 128, "enemy1_move%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("enemy1_move0", "enemy1_move0", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("enemy1_move1", "enemy1_move1", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("enemy1_move2", "enemy1_move2", 0, 0, 76, 72, 0x00FF00);
	op->AddPic("enemy1_move3", "enemy1_move3", 0, 0, 76, 72, 0x00FF00);
	op->AddPic("enemy1_move4", "enemy1_move4", 0, 0, 88, 76, 0x00FF00);
	op->AddPic("enemy1_move5", "enemy1_move5", 0, 0, 76, 72, 0x00FF00);
	op->AddPic("enemy1_move6", "enemy1_move6", 0, 0, 76, 76, 0x00FF00);
	m_Ani[9].AddFrame("enemy1_move0", -5, -37, 4);
	m_Ani[9].AddFrame("enemy1_move1", -6, -37, 4);
	m_Ani[9].AddFrame("enemy1_move2", -6, -35, 4);
	m_Ani[9].AddFrame("enemy1_move3", -6, -35, 4);
	m_Ani[9].AddFrame("enemy1_move4", -9, -37, 4);
	m_Ani[9].AddFrame("enemy1_move5", -7, -35, 4);
	m_Ani[9].AddFrame("enemy1_move6", -7, -37, 4);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\enemy1\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "enemy1_damage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("enemy1_damage0", "enemy1_damage0", 0, 0, 84, 72, 0x00FF00);
	op->AddPic("enemy1_damage1", "enemy1_damage1", 0, 0, 84, 72, 0x00FF00);
	op->AddPic("enemy1_damage2", "enemy1_damage2", 0, 0, 92, 92, 0x00FF00);
	op->AddPic("enemy1_damage3", "enemy1_damage3", 0, 0, 92, 92, 0x00FF00);
	m_Ani[10].AddFrame("enemy1_move0", -5, -37, 4);
	m_Ani[10].AddFrame("enemy1_damage0", -1, -35, 4);
	m_Ani[10].AddFrame("enemy1_damage1", -1, -35, 4);
	m_Ani[10].AddFrame("enemy1_damage2", -9, -45, 4);
	m_Ani[10].AddFrame("enemy1_damage3", -9, -45, 4);

	for (int i = 0; i < 9; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_eat\\eat_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_eat%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_eat0", "kirby_eat0", 0, 0, 180, 76, 0x00FF00);
	op->AddPic("kirby_eat1", "kirby_eat1", 0, 0, 196, 76, 0x00FF00);
	op->AddPic("kirby_eat2", "kirby_eat2", 0, 0, 212, 88, 0x00FF00);
	op->AddPic("kirby_eat3", "kirby_eat3", 0, 0, 224, 88, 0x00FF00);
	op->AddPic("kirby_eat4", "kirby_eat4", 0, 0, 236, 88, 0x00FF00);
	op->AddPic("kirby_eat5", "kirby_eat5", 0, 0, 252, 88, 0x00FF00);
	op->AddPic("kirby_eat6", "kirby_eat6", 0, 0, 236, 88, 0x00FF00);
	op->AddPic("kirby_eat7", "kirby_eat7", 0, 0, 244, 88, 0x00FF00);
	op->AddPic("kirby_eat8", "kirby_eat8", 0, 0, 256, 88, 0x00FF00);

	m_Ani[11].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[11].AddFrame("kirby_eat0", 19, -37, 4);
	m_Ani[11].AddFrame("kirby_eat1", 19, -37, 4);
	m_Ani[11].AddFrame("kirby_eat2", -21, -43, 4);
	m_Ani[11].AddFrame("kirby_eat3", -23, -43, 4);
	m_Ani[11].AddFrame("kirby_eat4", 15, -43, 4);
	m_Ani[11].AddFrame("kirby_eat5", 15, -43, 4);
	m_Ani[11].AddFrame("kirby_eat6", -5, -43, 4);
	m_Ani[11].AddFrame("kirby_eat7", -5, -43, 4);
	m_Ani[11].AddFrame("kirby_eat8", -3, -43, 4);

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_bigidle\\bigidle_0%d.bmp", i);
		sprintf_s(str2, 128, "bigidle%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("bigidle0", "bigidle0", 0, 0, 100, 88, 0x00FF00);
	op->AddPic("bigidle1", "bigidle1", 0, 0, 100, 88, 0x00FF00);

	m_Ani[12].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[12].AddFrame("bigidle0", 0, -43, 4);
	m_Ani[12].AddFrame("bigidle1", 0, -43, 4);

	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_swallow\\swallow_0%d.bmp", i);
		sprintf_s(str2, 128, "swallow%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("swallow0", "swallow0", 0, 0, 120, 56, 0x00FF00);
	op->AddPic("swallow1", "swallow1", 0, 0, 128, 44, 0x00FF00);
	op->AddPic("swallow2", "swallow2", 0, 0, 104, 56, 0x00FF00);
	op->AddPic("swallow3", "swallow3", 0, 0, 72, 88, 0x00FF00);
	op->AddPic("swallow4", "swallow4", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("swallow5", "swallow5", 0, 0, 88, 72, 0x00FF00);

	m_Ani[13].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[13].AddFrame("swallow0", 0, -27, 4);
	m_Ani[13].AddFrame("swallow1", 0, -21, 4);
	m_Ani[13].AddFrame("swallow2", 0, -27, 4);
	m_Ani[13].AddFrame("swallow3", 0, -43, 4);
	m_Ani[13].AddFrame("swallow4", 0, -33, 4);
	m_Ani[13].AddFrame("swallow5", 0, -35, 4);

	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_spit\\spit_0%d.bmp", i);
		sprintf_s(str2, 128, "spit%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("spit0", "spit0", 0, 0, 200, 88, 0x00FF00);
	op->AddPic("spit1", "spit1", 0, 0, 240, 88, 0x00FF00);
	op->AddPic("spit2", "spit2", 0, 0, 268, 84, 0x00FF00);
	op->AddPic("spit3", "spit3", 0, 0, 84, 84, 0x00FF00);
	op->AddPic("spit4", "spit4", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("spit5", "spit5", 0, 0, 84, 76, 0x00FF00);

	m_Ani[14].AddFrame("bigidle0", 0, -43, 4);
	m_Ani[14].AddFrame("spit0", -2, -43, 4);
	m_Ani[14].AddFrame("spit1", 2, -43, 4);
	m_Ani[14].AddFrame("spit2", 0, -41, 4);
	m_Ani[14].AddFrame("spit3", 0, -41, 4);
	m_Ani[14].AddFrame("spit4", -2, -39, 4);
	m_Ani[14].AddFrame("spit5", -4, -37, 4);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_spit\\star_0%d.bmp", i);
		sprintf_s(str2, 128, "star%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("star0", "star0", 0, 0, 88, 84, 0x00FF00);
	op->AddPic("star1", "star1", 0, 0, 92, 96, 0x00FF00);
	op->AddPic("star2", "star2", 0, 0, 88, 84, 0x00FF00);
	op->AddPic("star3", "star3", 0, 0, 92, 96, 0x00FF00);

	m_Ani[15].AddFrame("bigidle0", 0, -43, 4);
	m_Ani[15].AddFrame("star0", -2, -41, 4);
	m_Ani[15].AddFrame("star1", 2, -44, 4);
	m_Ani[15].AddFrame("star2", 0, -41, 4);
	m_Ani[15].AddFrame("star3", 0, -44, 4);


	for (int i = 0; i < 14; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_bigwalk\\bigwalk_0%d.bmp", i);
		sprintf_s(str2, 128, "bigwalk%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("bigwalk0", "bigwalk0", 0, 0, 92, 96, 0x00FF00);
	op->AddPic("bigwalk1", "bigwalk1", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk2", "bigwalk2", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk3", "bigwalk3", 0, 0, 92, 92, 0x00FF00);
	op->AddPic("bigwalk4", "bigwalk4", 0, 0, 92, 88, 0x00FF00);
	op->AddPic("bigwalk5", "bigwalk5", 0, 0, 96, 84, 0x00FF00);
	op->AddPic("bigwalk6", "bigwalk6", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk7", "bigwalk7", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk8", "bigwalk8", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk9", "bigwalk9", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk10", "bigwalk10", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk11", "bigwalk11", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk12", "bigwalk12", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk13", "bigwalk13", 0, 0, 100, 92, 0x00FF00);

	m_Ani[16].AddFrame("bigidle0", 0, -43, 4);
	m_Ani[16].AddFrame("bigwalk0", -2, -47, 4);
	m_Ani[16].AddFrame("bigwalk1", 0, -47, 4);
	m_Ani[16].AddFrame("bigwalk2", 0, -45, 4);
	m_Ani[16].AddFrame("bigwalk3", -2, -45, 4);
	m_Ani[16].AddFrame("bigwalk4", -2, -43, 4);
	m_Ani[16].AddFrame("bigwalk5", -4, -41, 4);
	m_Ani[16].AddFrame("bigwalk6", -4, -45, 4);
	m_Ani[16].AddFrame("bigwalk7", -4, -45, 4);
	m_Ani[16].AddFrame("bigwalk8", -4, -47, 4);
	m_Ani[16].AddFrame("bigwalk9", -4, -47, 4);
	m_Ani[16].AddFrame("bigwalk10", -4, -45, 4);
	m_Ani[16].AddFrame("bigwalk11", -4, -45, 4);
	m_Ani[16].AddFrame("bigwalk12", -4, -45, 4);
	m_Ani[16].AddFrame("bigwalk13", -4, -45, 4);


	for (int i = 0; i < 7; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_bigjump\\bigjump_0%d.bmp", i);
		sprintf_s(str2, 128, "bigjump%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("bigjump0", "bigjump0", 0, 0, 84, 124, 0x00FF00);
	op->AddPic("bigjump1", "bigjump1", 0, 0, 92, 92, 0x00FF00);
	op->AddPic("bigjump2", "bigjump2", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigjump3", "bigjump3", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigjump4", "bigjump4", 0, 0, 104, 92, 0x00FF00);
	op->AddPic("bigjump5", "bigjump5", 0, 0, 100, 92, 0x00FF00);
	op->AddPic("bigjump6", "bigjump6", 0, 0, 116, 72, 0x00FF00);

	m_Ani[17].AddFrame("bigidle0", 0, -43, 4);
	m_Ani[17].AddFrame("bigjump0", 4, -61, 4);
	m_Ani[17].AddFrame("bigjump1", 4, -66, 4);
	m_Ani[17].AddFrame("bigjump2", 4, -60, 4);
	m_Ani[17].AddFrame("bigjump3", 4, -58, 4);
	m_Ani[17].AddFrame("bigjump4", 4, -54, 4);
	m_Ani[17].AddFrame("bigjump5", 2, -50, 4);
	m_Ani[17].AddFrame("bigjump6", 2, -36, 4);


	for (int i = 0; i < 16; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\fly_0%d.bmp", i);
		sprintf_s(str2, 128, "fly%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("fly0", "fly0", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("fly1", "fly1", 0, 0, 88, 64, 0x00FF00);
	op->AddPic("fly2", "fly2", 0, 0, 88, 93, 0x00FF00);
	op->AddPic("fly3", "fly3", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("fly4", "fly4", 0, 0, 88, 101, 0x00FF00);
	op->AddPic("fly5", "fly5", 0, 0, 96, 100, 0x00FF00);
	op->AddPic("fly6", "fly6", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly7", "fly7", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly8", "fly8", 0, 0, 100, 96, 0x00FF00);
	op->AddPic("fly9", "fly9", 0, 0, 104, 96, 0x00FF00);
	op->AddPic("fly10", "fly10", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly11", "fly11", 0, 0, 96, 100, 0x00FF00);
	op->AddPic("fly12", "fly12", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly13", "fly13", 0, 0, 96, 100, 0x00FF00);
	op->AddPic("fly14", "fly14", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("fly15", "fly15", 0, 0, 88, 93, 0x00FF00);

	m_Ani[18].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[18].AddFrame("fly0", 0, -35, 4);
	m_Ani[18].AddFrame("fly1", 4, -31, 4);
	m_Ani[18].AddFrame("fly2", 4, -46, 4);
	m_Ani[18].AddFrame("fly3", 0, -48, 4);
	m_Ani[18].AddFrame("fly4", -4, -50, 4);
	m_Ani[18].AddFrame("fly5", -2, -49, 4);
	m_Ani[18].AddFrame("fly6", -2, -47, 4);
	m_Ani[18].AddFrame("fly7", -1, -47, 4);
	m_Ani[18].AddFrame("fly8", -4, -47, 4);
	m_Ani[18].AddFrame("fly9", -6, -47, 4);
	m_Ani[18].AddFrame("fly10", -2, -47, 4);
	m_Ani[18].AddFrame("fly11", -2, -49, 4);
	m_Ani[18].AddFrame("fly12", -2, -47, 4);
	m_Ani[18].AddFrame("fly13", -2, -49, 4);
	m_Ani[18].AddFrame("fly14", -10, -48, 4);
	m_Ani[18].AddFrame("fly15", -6, -46, 4);


	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\air_0%d.bmp", i);
		sprintf_s(str2, 128, "air%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("air0", "air0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("air1", "air1", 0, 0, 88, 74, 0x00FF00);
	op->AddPic("air2", "air2", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("air3", "air3", 0, 0, 88, 105, 0x00FF00);
	op->AddPic("air4", "air4", 0, 0, 88, 78, 0x00FF00);
	op->AddPic("air5", "air5", 0, 0, 88, 64, 0x00FF00);

	m_Ani[19].AddFrame("fly15", 10, -46, 4);
	m_Ani[19].AddFrame("air0", 95, -43, 4);
	m_Ani[19].AddFrame("air1", 95, -46, 4);
	m_Ani[19].AddFrame("air2", 95, -43, 4);
	m_Ani[19].AddFrame("air3", 95, -41, 4);
	m_Ani[19].AddFrame("air4", 95, -45, 4);
	m_Ani[19].AddFrame("air5", 95, -49, 4);


	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\texiao\\star\\stardamage%d.bmp", i);
		sprintf_s(str2, 128, "stardamage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("stardamage0", "stardamage0", 0, 0, 81, 80, 0x00FF00);
	op->AddPic("stardamage1", "stardamage1", 0, 0, 81, 80, 0x00FF00);
	op->AddPic("stardamage2", "stardamage2", 0, 0, 80, 79, 0x00FF00);
	op->AddPic("stardamage3", "stardamage3", 0, 0, 80, 80, 0x00FF00);

	m_Ani[20].AddFrame("star0", -2, -41, 4);
	m_Ani[20].AddFrame("stardamage0", -1, -35, 4);
	m_Ani[20].AddFrame("stardamage1", -2, -33, 4);
	m_Ani[20].AddFrame("stardamage2", 2, -37, 4);
	m_Ani[20].AddFrame("stardamage3", 1, -32, 4);

	for (int i = 0; i < 5; ++i)
	{
		sprintf_s(str1, 128, "pic\\bg\\lobby\\door_0%d.bmp", i);
		sprintf_s(str2, 128, "door%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("door0", "door0", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door1", "door1", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door2", "door2", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door3", "door3", 0, 0, 64, 128, 0x00FF00);
	op->AddPic("door3", "door3", 0, 0, 64, 128, 0x00FF00);

	m_Ani[21].AddFrame("door0", 0, -64, 4);
	m_Ani[21].AddFrame("door1", 0, -64, 4);
	m_Ani[21].AddFrame("door2", 0, -64, 4);
	m_Ani[21].AddFrame("door3", 0, -64, 4);
	m_Ani[21].AddFrame("door4", 0, -64, 4);

	for (int i = 0; i < 9; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_damage\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_damage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_damage0", "kirby_damage0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("kirby_damage1", "kirby_damage1", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("kirby_damage2", "kirby_damage2", 0, 0, 84, 72, 0x00FF00);
	op->AddPic("kirby_damage3", "kirby_damage3", 0, 0, 68, 80, 0x00FF00);
	op->AddPic("kirby_damage4", "kirby_damage4", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_damage5", "kirby_damage5", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("kirby_damage6", "kirby_damage6", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("kirby_damage7", "kirby_damage7", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("kirby_damage8", "kirby_damage8", 0, 0, 76, 80, 0x00FF00);

	m_Ani[22].AddFrame("kirby_idle0", 0, -35, 4);
	m_Ani[22].AddFrame("kirby_damage0", -3, -43, 4);
	m_Ani[22].AddFrame("kirby_damage1", -3, -33, 4);
	m_Ani[22].AddFrame("kirby_damage2", -5, -35, 4);
	m_Ani[22].AddFrame("kirby_damage3", -5, -39, 4);
	m_Ani[22].AddFrame("kirby_damage4", -7, -35, 4);
	m_Ani[22].AddFrame("kirby_damage5", -3, -33, 4);
	m_Ani[22].AddFrame("kirby_damage6", -3, -35, 4);
	m_Ani[22].AddFrame("kirby_damage7",  3, -37, 4);
	m_Ani[22].AddFrame("kirby_damage8",  3, -39, 4);
	
	
	for (int i = 0; i < 3; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\idle\\idle_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_idle%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("boss_idle0", "boss_idle0", 0, 0, 212, 296, 0x00FF00);
	op->AddPic("boss_idle1", "boss_idle1", 0, 0, 212, 316, 0x00FF00);
	op->AddPic("boss_idle2", "boss_idle2", 0, 0, 212, 324, 0x00FF00);

	m_Ani[23].AddFrame("boss_idle0", 1, -149, 4);
	m_Ani[23].AddFrame("boss_idle1", 1, -158, 4);
	m_Ani[23].AddFrame("boss_idle2", 1, -160, 4);


	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\damage\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_damage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("boss_damage0", "boss_damage0", 0, 0, 208, 388, 0x00FF00);
	op->AddPic("boss_damage1", "boss_damage1", 0, 0, 212, 376, 0x00FF00);

	m_Ani[24].AddFrame("boss_idle1", 1, -158, 4);
	m_Ani[24].AddFrame("boss_damage0", -1, -193, 4);
	m_Ani[24].AddFrame("boss_damage1", 1, -167, 4);


	for (int i = 0; i < 5; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\attack\\attack_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_attack%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("boss_attack0", "boss_attack0", 0, 0, 208, 376, 0x00FF00);
	op->AddPic("boss_attack1", "boss_attack1", 0, 0, 212, 368, 0x00FF00);
	op->AddPic("boss_attack2", "boss_attack2", 0, 0, 209, 370, 0x00FF00);
	op->AddPic("boss_attack3", "boss_attack3", 0, 0, 209, 370, 0x00FF00);
	op->AddPic("boss_attack4", "boss_attack4", 0, 0, 209, 370, 0x00FF00);

	m_Ani[25].AddFrame("boss_idle1", 1, -158, 4);
	m_Ani[25].AddFrame("boss_attack0",  1, -188, 4);
	m_Ani[25].AddFrame("boss_attack1", -1, -184, 4);
	m_Ani[25].AddFrame("boss_attack2", -1, -174, 4);
	m_Ani[25].AddFrame("boss_attack3", -2, -166, 4);
	m_Ani[25].AddFrame("boss_attack4", -1, -149, 4);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\attack\\hand_0%d.bmp", i);
		sprintf_s(str2, 128, "hand%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("hand0", "hand0", 0, 0, 168, 128, 0x00FF00);
	op->AddPic("hand1", "hand1", 0, 0, 164, 116, 0x00FF00);
	op->AddPic("hand2", "hand2", 0, 0, 168, 100, 0x00FF00);
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);

	m_Ani[26].AddFrame("hand0", -2, -63, 4);
	m_Ani[26].AddFrame("hand1", 0, -97, 4);
	m_Ani[26].AddFrame("hand2", -2, -65, 4);
	m_Ani[26].AddFrame("hand3", -2, -59, 4);

	for (int i = 0; i < 8; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\weapon\\weapon_0%d.bmp", i);
		sprintf_s(str2, 128, "stone_weapon%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("stone_weapon0", "stone_weapon0", 0, 0, 84, 80, 0x00FF00);
	op->AddPic("stone_weapon1", "stone_weapon1", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("stone_weapon2", "stone_weapon2", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("stone_weapon3", "stone_weapon3", 0, 0, 88, 76, 0x00FF00);
	op->AddPic("stone_weapon4", "stone_weapon4", 0, 0, 84, 80, 0x00FF00);
	op->AddPic("stone_weapon5", "stone_weapon5", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("stone_weapon6", "stone_weapon6", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("stone_weapon7", "stone_weapon7", 0, 0, 88, 76, 0x00FF00);

	m_Ani[27].AddFrame("stone_weapon0", 4, -40, 4);
	m_Ani[27].AddFrame("stone_weapon1", 0, -44, 4);
	m_Ani[27].AddFrame("stone_weapon2", 0, -41, 4);
	m_Ani[27].AddFrame("stone_weapon3", -1, -37, 4);
	m_Ani[27].AddFrame("stone_weapon4", 0, -39, 4);
	m_Ani[27].AddFrame("stone_weapon5", 0, -43, 4);
	m_Ani[27].AddFrame("stone_weapon6", -2, -41, 4);
	m_Ani[27].AddFrame("stone_weapon7", 1, -37, 4);


	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\death\\death_0%d.bmp", i);
		sprintf_s(str2, 128, "stone_death%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("stone_death0", "stone_death0", 0, 0, 212, 444, 0x00FF00);
	op->AddPic("stone_death1", "stone_death1", 0, 0, 208, 432, 0x00FF00);

	m_Ani[28].AddFrame("boss_idle1", 1, -158, 4);
	m_Ani[28].AddFrame("stone_death0", 1, -133, 4);
	m_Ani[28].AddFrame("stone_death1", -1, -135, 4);


	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\death\\enemy_death0%d.bmp", i);
		sprintf_s(str2, 128, "boss_deathtx%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("boss_deathtx0", "boss_deathtx0", 0, 0, 192, 192, 0x00FF00);
	op->AddPic("boss_deathtx1", "boss_deathtx1", 0, 0, 232, 112, 0x00FF00);
	op->AddPic("boss_deathtx2", "boss_deathtx2", 0, 0, 344, 340, 0x00FF00);
	op->AddPic("boss_deathtx3", "boss_deathtx3", 0, 0, 268, 132, 0x00FF00);
	op->AddPic("boss_deathtx4", "boss_deathtx4", 0, 0, 128, 128, 0x00FF00);
	op->AddPic("boss_deathtx5", "boss_deathtx5", 0, 0, 228, 144, 0x00FF00);

	m_Ani[29].AddFrame("boss_idle1", 1, -158, 4);
	m_Ani[29].AddFrame("boss_deathtx0", 1, -133, 4);
	m_Ani[29].AddFrame("boss_deathtx1", -1, -135, 4);
	m_Ani[29].AddFrame("boss_deathtx2", 1, -133, 4);
	m_Ani[29].AddFrame("boss_deathtx3", -1, -135, 4);
	m_Ani[29].AddFrame("boss_deathtx4", 1, -133, 4);
	m_Ani[29].AddFrame("boss_deathtx5", -1, -135, 4);

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\UI\\kirby\\kirbyblood_0%d.bmp", i);
		sprintf_s(str2, 128, "kirbyblood%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirbyblood0", "kirbyblood0", 0, 0, 100, 56, 0x00FF00);
	op->AddPic("kirbyblood1", "kirbyblood1", 0, 0, 12, 48, 0x00FF00);

	m_Ani[30].AddFrame("kirbyblood0", 47, -23, 4);
	m_Ani[30].AddFrame("kirbyblood1", 7, -23, 4);

	m_curA = 0;
	
	m_play = false;
	m_Ani[m_curA].RePlay();
	x = 500;
	y = 700;
	m_curF1 = 0;
	m_curF2 = 1;
	m_speed = 10;
	m_curS = 1;
	if (m_curF2 > m_Ani[m_curA].GetSize())
		m_curF2 = 0;
}

void CTest::Run()
{
	COutput* op = COutput::GetOP();
	PGI gi = CGameInput::GetGI();
	FRAME* f2 = m_Ani[m_curA].GetFrameD(m_curF2);
	if (m_play)
	{
		m_Ani[m_curA].SetPos(x, y);
		m_Ani[m_curA].Run();
		if (m_Ani[m_curA].GetState() == A_STOP)
		{
			m_Ani[m_curA].RePlay();
		}
		f2 = m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
	}
	else
	{
		FRAME* f1 = m_Ani[m_curA].GetFrameD(m_curF1);
		f2 = m_Ani[m_curA].GetFrameD(m_curF2);
		op->DrawPic(f1->key, x + f1->offx, y + f1->offy);
		op->DrawPic(f2->key, x + f2->offx, y + f2->offy);
		if (gi->GetKeyState(_GI_K_W) == _KS_UC)
		{
			f2->offy -= m_curS;
		}
		else if (gi->GetKeyState(_GI_K_S) == _KS_UC)
		{
			f2->offy += m_curS;
		}
		if (gi->GetKeyState(_GI_K_A) == _KS_UC)
		{
			f2->offx -= m_curS;
		}
		else if (gi->GetKeyState(_GI_K_D) == _KS_UC)
		{
			f2->offx += m_curS;
		}
		if (gi->GetKeyState(_GI_K_SPACE) == _KS_DC)
		{
			m_curS = m_speed;
		}
		else if (gi->GetKeyState(_GI_K_SPACE) == _KS_UC)
		{
			m_curS = 1;
		}

		if (gi->GetKeyState(_GI_K_LEFT) == _KS_UC)
		{
			m_curF1 -= 1;
			if (m_curF1 < 0)
			{
				m_curF1 = m_Ani[m_curA].GetSize() - 1;
				m_curF2 = 0;
			}
			else
			{
				m_curF2 = m_curF1 + 1;
				if (m_curF2 >= m_Ani[m_curA].GetSize())
					m_curF2 = 0;
			}
		}
		else if (gi->GetKeyState(_GI_K_RIGHT) == _KS_UC)
		{
			m_curF2 += 1;
			if (m_curF2 >= m_Ani[m_curA].GetSize())
			{
				m_curF2 = 0;
				m_curF1 = m_Ani[m_curA].GetSize() - 1;
			}
			else
			{
				m_curF1 = m_curF2 - 1;
			}
		}

		if (gi->GetKeyState(_GI_K_UP) == _KS_UC)
		{
			m_curA -= 1;
			if (m_curA < 0)
				m_curA = m_AMax - 1;
			m_curF1 = 0;
			m_curF2 = 1;
			if (m_curF2 >= m_Ani[m_curA].GetSize())
			{
				m_curF2 = 0;
			}
		}
		else if (gi->GetKeyState(_GI_K_DOWN) == _KS_UC)
		{
			m_curA += 1;
			if (m_curA >= m_AMax)
				m_curA = 0;
			m_curF1 = 0;
			m_curF2 = 1;
			if (m_curF2 >= m_Ani[m_curA].GetSize())
			{
				m_curF2 = 0;
			}
		}
	}
	if (gi->GetKeyState(_GI_K_J) == _KS_UC)
	{
		m_play = !m_play;
		if (m_play)
		{
			m_Ani[m_curA].RePlay();
			m_Ani[m_curA].SetFrame(m_curF2);
		}
		else
		{
			m_curF2 = m_Ani[m_curA].GetCurFrameI();
			m_curF1 = m_curF2 - 1;
			if (m_curF1 < 0)
			{
				m_curF1 = m_Ani[m_curA].GetSize() - 1;
			}
		}
	}
	char str[128];
	sprintf_s(str, 128, "A = %d, id = %s, offx = %d, offy = %d",
		m_curA, f2->key, f2->offx, f2->offy);
	op->DrawLine(0, 700, 1000, 700, RGB(179, 111, 74));
	op->DrawRect(x - 1, x + 1, y - 1, y + 1, RGB(0, 255, 0));
	op->DrawWenZi(str, 10, 20);
}

void CTest::End()
{
}
