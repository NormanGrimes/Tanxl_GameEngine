#pragma once

#include "Tanxl_OpenGL_Draw.h"

#include <Windows.h>

const static int Health_Slot_Length{ 22 };
const static std::string MainVersion{ "3" };
const static std::string SubVersion{ "31" };
const static std::wstring wMainVersion{ L"3" };
const static std::wstring wSubVersion{ L"31" };

static FontBase* Font{ &FontBase::GetFontBase() };

static GameObject* Character{ GameObjectBase::GetObjectBase().Get_Main_Character()};

OpenGL_Draw& OpenGL_Draw::GetOpenGLBase(int ScreenWidth, int ScreenHeight, bool Window_Adjust)
{
	static OpenGL_Draw* OGD{ new OpenGL_Draw(ScreenWidth, ScreenHeight, Window_Adjust) };
	if ((OGD->_Screen_Length._Coord_X != ScreenWidth) && (OGD->_Screen_Length._Coord_Y != ScreenHeight))
		OGD->Set_DisplaySize(ScreenWidth, ScreenHeight);
	return *OGD;
}

OpenGL_Draw::OpenGL_Draw(int ScreenWidth, int ScreenHeight, bool Window_Adjust) : _vao(), _vbo(), _Font_vbo(),
_Screen_Length(ScreenWidth, ScreenHeight), _Main_Window(nullptr), _Window_Adjust_Enable(Window_Adjust),
_Clear_Function(true), _PreLoads(0), _StateInfor(), Tanxl_ClassBase("1.4"), StartMenuLayer(new Layer(this)),
AdjustPlayerLayer(new Layer(this)), PlayerHealthLayer(new Layer(this)), GameStateLayer(new Layer(this)),
GameEventLayer(new Layer(this)), GameTalkLayer(new Layer(this)), MiddleLayer(new Layer(this)),
_TMC(new TextureMemoryControl(5, 20))
{
	this->_Texture_Static_Slot = new int[5];
	this->_Texture_Dynamic_Slot = new int[20];
}

void OpenGL_Draw::Init_Texture_Slot()
{
	for (int i{ 0 }; i < 25; ++i)
	{
		glBindBuffer(GL_ARRAY_BUFFER, _vbo[i]);

		glBufferData(GL_ARRAY_BUFFER, sizeof(TanxlOD::textureCoordinates), TanxlOD::textureCoordinates, GL_STATIC_DRAW);

		glActiveTexture(GL_TEXTURE5 + i);

		glBindTexture(GL_TEXTURE_2D, 1);
	}
}

const std::string OpenGL_Draw::Get_Version()
{
	return Tanxl_ClassBase::Get_Version();
}

void OpenGL_Draw::init(GameStateBase* State)
{
	if (!glfwInit()) { exit(EXIT_FAILURE); }
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	std::string VersionTag{ "Tanxl_GAME /// 0." + MainVersion + "B" + SubVersion };
	_Main_Window = glfwCreateWindow(_Screen_Length._Coord_X, _Screen_Length._Coord_Y, VersionTag.c_str(), NULL, NULL);
	if (_Main_Window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(_Main_Window);

	if (glewInit() != GLEW_OK)
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		glfwTerminate();
		return;
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	if (_Window_Adjust_Enable)
		glfwSetFramebufferSizeCallback(_Main_Window, TanxlOD::framebuffer_size_callback);
	else
		glfwSetWindowSizeLimits(_Main_Window, 960, 800, 960, 800);

	glfwSwapInterval(1);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glClearColor(0.0, 0.0, 0.0, 1.0);
	glClearDepth(1.0f);

	this->_Scene_Int = State->Get_StateLength();

	this->_Insta_RenderingProgram = OpenGL_Render::createShaderProgram("Shader/Tanxl_Inst_01_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl");
	this->_Fonts_RenderingProgram = OpenGL_Render::createShaderProgram("Shader/Tanxl_Fonts_01_VertShader.glsl", "Shader/Tanxl_Fonts_01_FragShader.glsl");

	MiddleLayer->Init_Shader("Shader/Tanxl_State_03_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl", 6 * 30);
	GameTalkLayer->Init_Shader("Shader/Tanxl_GameUI_02_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl", 12);
	GameStateLayer->Init_Shader("Shader/Tanxl_State_01_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl");
	GameEventLayer->Init_Shader("Shader/Tanxl_State_04_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl");
	PlayerHealthLayer->Init_Shader("Shader/Tanxl_GameUI_01_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl");
	AdjustPlayerLayer->Init_Shader("Shader/Tanxl_Player_01_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl", 6);
	StartMenuLayer->Init_Shader("Shader/Tanxl_State_02_VertShader.glsl", "Shader/Tanxl_Game_01_FragShader.glsl", 6);

	glm::mat4 projection = glm::ortho(0.0f, static_cast<GLfloat>(_Screen_Length._Coord_X), 0.0f, static_cast<GLfloat>(_Screen_Length._Coord_Y));
	glUseProgram(this->_Fonts_RenderingProgram);
	glUniformMatrix4fv(4, 1, GL_FALSE, glm::value_ptr(projection));

	ECurren_Language UserLanguage{ Steam_Service::Get_User_Language() };
	std::cout << "UserLanguage Id :" << UserLanguage << std::endl;
	if ((UserLanguage != ECurren_Language::LANGUAGE_CHINESE) &&
		(UserLanguage != ECurren_Language::LANGUAGE_ENGLISH) &&
		(UserLanguage != ECurren_Language::LANGUAGE_FRENCH))
		UserLanguage = ECurren_Language::LANGUAGE_ENGLISH;

	Font->Set_Language(UserLanguage);

	static GameTips* Tips{ &GameTips::GetTipsBase() };
	Tips->ResetFonts(UserLanguage);

	glGenVertexArrays(1, &_vao[0]);
	glGenBuffers(1, &_Font_vbo[0]);
	glBindVertexArray(_vao[0]);
	glBindBuffer(GL_ARRAY_BUFFER, _Font_vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	glGenVertexArrays(1, &_vao[1]);
	glGenBuffers(1, _vbo);
	glBindVertexArray(_vao[1]);
	
	AdjustPlayerLayer->Set_UniformValue(4, this->_Scene_Int._Coord_Y);
	AdjustPlayerLayer->Set_UniformValue(5, this->_Scene_Int._Coord_X);

	PlayerHealthLayer->Set_UniformValue(2, this->_Scene_Int._Coord_Y);//SHeight
	PlayerHealthLayer->Set_UniformValue(3, this->_Scene_Int._Coord_X);//SWidth
	PlayerHealthLayer->Set_UniformValue(4, -0.94f);//HP UI MoveX
	PlayerHealthLayer->Set_UniformValue(5, -0.90f);//HP UI MoveY
	PlayerHealthLayer->Set_UniformValue(6, Character->Health()->Get_MaxHealth() + 2);//Health Init
	PlayerHealthLayer->Set_UniformValue(7, this->_Health_Image_Margin);
	PlayerHealthLayer->Set_UniformValue(14, Health_Slot_Length);

	GameStateLayer->Set_UniformValue(2, this->_Scene_Int._Coord_Y);//SHeight
	GameStateLayer->Set_UniformValue(3, this->_Scene_Int._Coord_X);//SWidth
	GameStateLayer->Set_UniformValue(6, this->_PreLoads);//PreLoads
	
	GameEventLayer->Set_UniformValue(2, this->_Scene_Int._Coord_Y);//SHeight
	GameEventLayer->Set_UniformValue(3, this->_Scene_Int._Coord_X);//SWidth
	GameEventLayer->Set_UniformValue(6, this->_PreLoads);//PreLoads

	Init_Texture_Slot();

	this->_Texture_Static_Slot[0] = _TMC->Append_Static_Texture();

	std::cout << "Static [0] = " << this->_Texture_Static_Slot[0] << std::endl;

	this->_MotionS.push_back(new Motion_Cycle(this->_Texture_Static_Slot[0], this));
	this->_MotionS.at(0)->Append_Montion_Image(TanxlOD::Princess_01_Blink);
	this->_MotionS.at(0)->Append_Montion_Image(TanxlOD::TexPrincess_01, 250);

	this->_MotionS.push_back(new Motion_Cycle(this->_Texture_Static_Slot[0], this, true));
	this->_MotionS.at(1)->Append_Montion_Image(TanxlOD::Princess_02_Run);
	this->_MotionS.at(1)->Set_Idle_Image(TanxlOD::TexPrincess_02);

	this->_MotionS.push_back(new Motion_Cycle(this->_Texture_Static_Slot[0], this));
	this->_MotionS.at(2)->Set_Idle_Image(TanxlOD::TexPrincess_03);

	this->_MotionS.push_back(new Motion_Cycle(this->_Texture_Static_Slot[0], this, true));
	this->_MotionS.at(3)->Append_Montion_Image(TanxlOD::Princess_04_Run);
	this->_MotionS.at(3)->Set_Idle_Image(TanxlOD::TexPrincess_04);

	this->_MotionS.push_back(new Motion_Cycle(this->_Texture_Static_Slot[0], this));
	this->_MotionS.at(4)->Append_Montion_Image(TanxlOD::Princess_01_Run);
	this->_MotionS.at(4)->Set_Idle_Image(TanxlOD::TexPrincess_01);
	
	AdjustPlayerLayer->Set_UniformValue(6, this->_Texture_Static_Slot[0]);

	GameTalkLayer->Set_ReuseTexture(2, TanxlOD::TexPrincess_01);
	GameTalkLayer->Set_ReuseTexture(3, TanxlOD::TexTextBackGround_01);

	PlayerHealthLayer->Set_ReuseTexture(8, TanxlOD::TexHealth_01_32x32);
	PlayerHealthLayer->Set_ReuseTexture(9, TanxlOD::TexPrincess_01_9x11);
	PlayerHealthLayer->Set_ReuseTexture(10, TanxlOD::TexObject_Slot_01);
	PlayerHealthLayer->Set_ReuseTexture(11, TanxlOD::TexObject_Slot_02);
	PlayerHealthLayer->Set_ReuseTexture(12, TanxlOD::TexObject_Slot_03);
	PlayerHealthLayer->Set_ReuseTexture(13, TanxlOD::TexObject_Slot_04);
	PlayerHealthLayer->Set_ReuseTexture(15, TanxlOD::TexEquipment[0]);
	PlayerHealthLayer->Set_ReuseTexture(16, TanxlOD::TexEquipment[0]);

	StartMenuLayer->Set_ReuseTexture(2, TanxlOD::TexStartMenuLogo_01);

	GameStateLayer->Set_ReuseTexture(TanxlOD::TexGrass_01);
	GameStateLayer->Set_ReuseTexture(TanxlOD::TexGrass_02);
	GameStateLayer->Set_ReuseTexture(TanxlOD::TexGrass_Snowy_01);
	GameStateLayer->Set_ReuseTexture(TanxlOD::TexGrass_Snowy_02);
	GameStateLayer->Set_ReuseTexture(TanxlOD::TexOcean_01);

	GameEventLayer->Set_ReuseTexture(8, TanxlOD::TexOcean_01);
	GameEventLayer->Set_ReuseTexture(9, TanxlOD::TexDirt_01);
	GameEventLayer->Set_ReuseTexture(10, TanxlOD::TexCoin_01_64x64);
	GameEventLayer->Set_ReuseTexture(11, TanxlOD::TexMedic_01_64x64);
	GameEventLayer->Set_ReuseTexture(12, TanxlOD::TexSecretCore_01_64x64);
	GameEventLayer->Set_ReuseTexture(13, TanxlOD::TexLockedDoor_Red);
	GameEventLayer->Set_ReuseTexture(14, TanxlOD::TexLockedDoor_Blue);

	glBindVertexArray(0);

	glm::vec3 translations[30]{};
	glm::vec4 InstColorA[6]{
		glm::vec4(0.1f, 1.0f, 1.0f, 1.0),
		glm::vec4(0.6f, 0.7f, 1.0f, 1.0),
		glm::vec4(0.6f, 0.7f, 1.0f, 1.0),
		glm::vec4(0.1f, 1.0f, 1.0f, 1.0),
		glm::vec4(0.6f, 0.7f, 1.0f, 1.0),
		glm::vec4(0.6f, 0.7f, 1.0f, 1.0) };
	glm::vec4 InstColorB[6]{
		glm::vec4(1.0f, 1.0f, 0.1f, 1.0),
		glm::vec4(0.9f, 0.7f, 0.6f, 1.0),
		glm::vec4(0.9f, 0.7f, 0.6f, 1.0),
		glm::vec4(1.0f, 1.0f, 0.1f, 1.0),
		glm::vec4(0.9f, 0.7f, 0.6f, 1.0),
		glm::vec4(0.9f, 0.7f, 0.6f, 1.0) };

	int Instance_Cnt{ 0 };
	double BeginHeight{ ((this->_Scene_Int._Coord_Y) / 2.0f) * State->Get_Each_Height() - State->Get_Each_Height() / 2.0f};
	for (int Height{ 0 }; Height < (5); ++Height)
	{
		double BeginWidth{ -((this->_Scene_Int._Coord_X) / 2.0f) * State->Get_Each_Width() + State->Get_Each_Width() / 2.0f};
		for (int Width{ 0 }; Width < (6); ++Width)
		{
			translations[Instance_Cnt].x = static_cast<float>(BeginWidth);
			translations[Instance_Cnt].y = static_cast<float>(BeginHeight);

			if ((Instance_Cnt / 6) % 2 == 1)
				translations[Instance_Cnt].z = static_cast<float>((Instance_Cnt + 1) % 2);
			else
				translations[Instance_Cnt].z = static_cast<float>(Instance_Cnt % 2);

			++Instance_Cnt;
			BeginWidth += State->Get_Each_Width();
		}
		BeginHeight -= State->Get_Each_Height();
	}

	GLuint _Inst_vbo[4]{};

	glGenBuffers(1, &_Inst_vbo[1]);
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * 30, &translations[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	glGenBuffers(1, &_Inst_vbo[2]);
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[2]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec4) * 6, &InstColorA[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	glGenBuffers(1, &_Inst_vbo[3]);
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[3]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec4) * 6, &InstColorB[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	float HalfW{ static_cast<float>(State->Get_Each_Width() / 2) };
	float HalfH{ static_cast<float>(State->Get_Each_Height() / 2) };

	float quadVertices[] = {
		// positions
		-HalfW,  HalfH,
		 HalfW, -HalfH,
		-HalfW, -HalfH,

		-HalfW,  HalfH,
		 HalfW, -HalfH,
		 HalfW,  HalfH,
	};
	glGenVertexArrays(1, &_vao[2]);
	glGenBuffers(1, &_Inst_vbo[0]);
	glBindVertexArray(_vao[2]);

	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);// Test VertShader uniform aPos
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(2);// Test VertShader uniform aOffset
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[1]); // this attribute comes from a different vertex buffer
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(4);// Test VertShader uniform ColorA
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[2]); // this attribute comes from a different vertex buffer
	glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(5);// Test VertShader uniform ColorB
	glBindBuffer(GL_ARRAY_BUFFER, _Inst_vbo[3]); // this attribute comes from a different vertex buffer
	glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glVertexAttribDivisor(2, 1); // tell OpenGL this is an instanced vertex attribute.
	glBindVertexArray(0);

	this->_StateInfor_Size = (this->_Scene_Int._Coord_Y + _PreLoads * 2) * (this->_Scene_Int._Coord_X + _PreLoads * 2);
	this->init_StateData(State);
}

void OpenGL_Draw::init_StateData(GameStateBase* State)
{
	std::cout << "___" << this->_Scene_Int._Coord_Y << "___" << this->_Scene_Int._Coord_X << "___" << this->_PreLoads << std::endl;

	float Half_Width{ (this->_Scene_Int._Coord_X - 1) / 2.0f };
	float Half_Height{ (this->_Scene_Int._Coord_Y - 1) / 2.0f };

	Character->Coord()->Get_Distance_Move()->_Coord_X = (2.0f / this->_Scene_Int._Coord_X) * Half_Width + (1.0f / this->_Scene_Int._Coord_X) * (8 - this->_PreLoads);
	Character->Coord()->Get_Distance_Move()->_Coord_Y = -(2.0f / this->_Scene_Int._Coord_Y) * Half_Height - (1.0f / this->_Scene_Int._Coord_Y) * (8 - this->_PreLoads);

	State->Get_Square_State().Set_State_Length(this->_Scene_Int._Coord_X, this->_Scene_Int._Coord_Y);
	State->Get_Square_State().Set_Move_State(this->_Pre_Move._Coord_X, this->_Pre_Move._Coord_Y, this->_PreLoads);

	Character->Coord()->Get_Distance_Move()->_Coord_X += static_cast<float>((this->_Pre_Move._Coord_X - 4) * State->Get_Each_Width());
	Character->Coord()->Get_Distance_Move()->_Coord_Y -= static_cast<float>((this->_Pre_Move._Coord_Y - 4) * State->Get_Each_Height());

	this->Set_Max_Middle_Frame(200);

	delete[] this->_StateInfor;
	this->_StateInfor = new glm::ivec2[this->_StateInfor_Size];
	State->Reload_State_Data(this->_PreLoads, this->_StateInfor);
	Update_VertData(this->_StateInfor);
}

void OpenGL_Draw::Update_VertData(glm::ivec2* StateInfor)
{
	for (int i{ 0 }; i < this->_StateInfor_Size + 1; ++i)
	{
		std::string Tag{ "Infor[" + std::to_string(i) + "]" };
		GameStateLayer->Set_UniformValue(Tag.c_str(), StateInfor[i]);

		GameEventLayer->Set_UniformValue(Tag.c_str(), StateInfor[i]);

#if _TANXL_OPENGLDRAW_RELOAD_STATE_DATA_OUTPUT_

		if (StateInfor[i].x != 0)
			Col(StateInfor[i].x);
		else
			Col(0x17);

		if(StateInfor[i].y == 1)
			Col(0x04);

		std::cout << StateInfor[i].x << "-" << StateInfor[i].y;
		Col();
		if (i % (this->_Scene_Int._Coord_X + this->_PreLoads * 2) == 0)
			std::cout << std::endl;
#endif
	}
}

GLFWwindow* OpenGL_Draw::Get_Window()const
{
	return this->_Main_Window;
}

void OpenGL_Draw::Set_PreLoad(int PreLoads)
{
	this->_PreLoads = PreLoads;
}

void OpenGL_Draw::Set_Clear(bool Clear)
{
	this->_Clear_Function = Clear;
}

void OpenGL_Draw::Set_PreMove(int PreMoveX, int PreMoveY)
{
	this->_Pre_Move._Coord_X = PreMoveX;
	this->_Pre_Move._Coord_Y = PreMoveY;
}

void OpenGL_Draw::Set_DisplaySize(int WindowWidth, int WindowHeight)
{
	this->_Screen_Length._Coord_X = WindowHeight;
	this->_Screen_Length._Coord_Y = WindowWidth;
	glViewport(0, 0, this->_Screen_Length._Coord_X, this->_Screen_Length._Coord_Y);
}

void OpenGL_Draw::Set_Max_Middle_Frame(int Max_Middle_Frame)
{
	this->_Max_Middle_Frame = Max_Middle_Frame;
}

void OpenGL_Draw::Set_Game_Status(EGame_Status Game_Status)
{
	this->_Game_Status = Game_Status;
}

void OpenGL_Draw::Set_Scene_Stop(bool Enable)
{
	this->_Is_Scene_Stop = Enable;
}

void OpenGL_Draw::Reinit_Texture(int CurrentId, const char* Texture)
{
	const GLuint Id{ static_cast<GLuint>(CurrentId) };

	glDeleteTextures(1, &Id);

	glBindBuffer(GL_ARRAY_BUFFER, _vbo[CurrentId]);

	glBufferData(GL_ARRAY_BUFFER, sizeof(TanxlOD::textureCoordinates), TanxlOD::textureCoordinates, GL_STATIC_DRAW);

	glActiveTexture(GL_TEXTURE0 + CurrentId);

	glBindTexture(GL_TEXTURE_2D, OpenGL_Render::loadTexture(Texture));
}

void OpenGL_Draw::Reload_MotionTexture()
{
	static InsertEventBase* IEB{ &InsertEventBase::GetInsertBase() };
	unsigned Insert_Status{ IEB->Get_Insert_Status() };
	if (this->_Game_Status == GAME_PLAYER_ACTIVE)
	{
		static unsigned LastStatus{ Insert_Status };
		if (Insert_Status & 0x01)
			this->_MotionS.at(4)->Start_Motion(this->_Delta_Time * 100);
		else if (Insert_Status & 0x02)
			this->_MotionS.at(1)->Start_Motion(this->_Delta_Time * 100);
		else if (Insert_Status & 0x04)
			this->_MotionS.at(2)->Idle_Image();
		else if (Insert_Status & 0x08)
			this->_MotionS.at(3)->Start_Motion(this->_Delta_Time * 100);
		else
		{
			if (LastStatus & 0x01)
				this->_MotionS.at(0)->Start_Motion(this->_Delta_Time * 100);
			else if (LastStatus & 0x02)
				this->_MotionS.at(1)->Idle_Image();
			else if (LastStatus & 0x04)
				this->_MotionS.at(2)->Idle_Image();
			else if (LastStatus & 0x08)
				this->_MotionS.at(3)->Idle_Image();
			else
				this->_MotionS.at(0)->Start_Motion(this->_Delta_Time * 100);
		}
		if (Insert_Status != 0)
			LastStatus = Insert_Status;
	}
}

void OpenGL_Draw::Destroy_Window()
{
	glfwDestroyWindow(_Main_Window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}

void OpenGL_Draw::Enable_State_Adjust(bool Enable)
{
	this->_Is_Adjust_Enable = Enable;
}

int OpenGL_Draw::Get_Adjust_Status() const
{
	return this->_Current_Status;
}

int OpenGL_Draw::Get_PreLoad() const
{
	return this->_PreLoads;
}

double OpenGL_Draw::Get_DeltaTime() const
{
	return this->_Delta_Time;
}

EGame_Status OpenGL_Draw::Get_Game_Status() const
{
	return this->_Game_Status;
}

void OpenGL_Draw::display(GLFWwindow* window, GameStateBase* State)
{
	static GameTips* Tips{ &GameTips::GetTipsBase() };
	static SoundBase* SB{ &SoundBase::GetSoundBase() };
	static InsertEventBase* IEB{ &InsertEventBase::GetInsertBase() };

	static float VersionFontSize{ 20.0f };
	static EGame_Status Last_Status{ EGame_Status::GAME_NO_STATUS };

	static int Last_Equipment_Id_0{ 0 };
	static int Last_Equipment_Id_1{ 0 };

	/*if (Character->Equip()->Get_Equipment_Id_0() != Last_Equipment_Id_0)
	{
		Last_Equipment_Id_0 = Character->Equip()->Get_Equipment_Id_0();
		Reinit_Texture(this->_Texture_Reuse_Slot[10], TanxlOD::TexEquipment[Last_Equipment_Id_0]);
		PlayerHealthLayer->Set_UniformValue(15, this->_Texture_Reuse_Slot[10]);
	}
	if (Character->Equip()->Get_Equipment_Id_1() != Last_Equipment_Id_1)
	{
		Last_Equipment_Id_1 = Character->Equip()->Get_Equipment_Id_1();
		Reinit_Texture(this->_Texture_Reuse_Slot[11], TanxlOD::TexEquipment[Last_Equipment_Id_1]);
		PlayerHealthLayer->Set_UniformValue(16, this->_Texture_Reuse_Slot[11]);
	}*/

	glBindVertexArray(_vao[1]);

	if (_Clear_Function)
	{
		glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
		this->_Clear_Function = false;
	}

	if ((!Character->Health()->Is_Alive()) && (_Draw_Status != 3) && (_Draw_Status != 4))
	{
		_Draw_Status = 3;
		IEB->Set_Key_Enable(false);
		Character->Money()->Pay_Money(Character->Money()->Get_Money());
	}

	if (_Draw_Status == 5)
	{
		if (this->_Middle_Frame == 0)
		{
			SB->Play_Sound("music/Game_Start.wav");
		}
		this->_Middle_Frame += this->_Delta_Time * 100;
		if (VersionFontSize > -800.0f)
			VersionFontSize -= 6.0f;
		if (VersionFontSize < -800.0f)
			VersionFontSize = -800.0f;

		if (this->_Middle_Frame > this->_Max_Middle_Frame)
		{
			this->_Draw_Status = 1;
		}

		if (this->_Middle_Frame > this->_Max_Middle_Frame / 2.0f)
		{
			this->_Game_Status = GAME_PLAYER_ACTIVE;
			Character->Health()->Set_Health(22, 22);

			GameStateLayer->Reload_Texture();
			GameStateLayer->Set_UniformValue(7, 0);
			GameStateLayer->Draw_Layer(this->_StateInfor_Size * 6);

			GameEventLayer->Reload_Texture();
			GameEventLayer->Draw_Layer(this->_StateInfor_Size * 6);

			Reload_MotionTexture();
			AdjustPlayerLayer->Draw_Layer();

			PlayerHealthLayer->Set_UniformValue(6, Character->Health()->Check_Health() + 2);
			PlayerHealthLayer->Reload_Texture();
			PlayerHealthLayer->Draw_Layer((6 + Health_Slot_Length) * 6);

			if (this->_Is_Scene_Stop)
			{
				GameTalkLayer->Reload_Texture();
				GameTalkLayer->Draw_Layer();
			}
		}
		else
		{
			this->_Game_Status = GAME_START_MENU;
		}

		if (this->_Middle_Frame > this->_Max_Middle_Frame)
		{
			VersionFontSize = -800.0f;
			this->_Middle_Frame = 0;
		}
	}
	else if (_Draw_Status == 4)
	{
		if (this->_Middle_Frame > this->_Max_Middle_Frame)
		{
			this->_Draw_Status = 2;
			IEB->Set_Key_Enable(true);
		}

		if (this->_Middle_Frame > this->_Max_Middle_Frame / 2.0f)
		{
			State->Reload_State_Data(this->_PreLoads, this->_StateInfor);
			Update_VertData(this->_StateInfor);
			Character->Health()->Set_Health(22, 22);
			this->_Game_Status = GAME_START_MENU;
		}
		else
		{
			this->_Game_Status = GAME_PLAYER_DEAD;
			
			GameStateLayer->Reload_Texture();
			GameStateLayer->Set_UniformValue(7, 0);
			GameStateLayer->Draw_Layer(this->_StateInfor_Size * 6);

			GameEventLayer->Reload_Texture();
			GameEventLayer->Draw_Layer(this->_StateInfor_Size * 6);

			Reload_MotionTexture();
			AdjustPlayerLayer->Draw_Layer();

			PlayerHealthLayer->Set_UniformValue(6, Character->Health()->Check_Health() + 2);
			PlayerHealthLayer->Reload_Texture();
			PlayerHealthLayer->Draw_Layer((6 + Health_Slot_Length) * 6);

			if (this->_Is_Scene_Stop)
			{
				GameTalkLayer->Reload_Texture();
				GameTalkLayer->Draw_Layer();
			}
		}

		this->_Middle_Frame += this->_Delta_Time * 100;
	}
	else
	{
		if (_Draw_Status == GAME_START_MENU)
		{
			if (IEB->Check_Key_Press(this->_Main_Window))
			{
				_Draw_Status = 5;
				this->_Middle_Frame = 0;
			}
		}
		else if (_Draw_Status == 2)
		{
			if (IEB->Check_Key_Press(this->_Main_Window))
			{
				_Draw_Status = 5;
				this->_Middle_Frame = 0;
			}
		}
		else if (_Draw_Status == 3)
		{
			_Draw_Status = 4;
			this->_Game_Status = GAME_PLAYER_DEAD;
			SB->Play_Sound("music/Game_Over.wav");
			SB->Random_BackGround_Music();
			Tips->Update_Count();
		}

		this->_Middle_Frame = 0;

		GameStateLayer->Reload_Texture();
		GameStateLayer->Set_UniformValue(7, 0);
		GameStateLayer->Draw_Layer(this->_StateInfor_Size * 6);

		GameEventLayer->Reload_Texture();
		GameEventLayer->Draw_Layer(this->_StateInfor_Size * 6);

		Reload_MotionTexture();
		AdjustPlayerLayer->Draw_Layer();

		PlayerHealthLayer->Set_UniformValue(6, Character->Health()->Check_Health() + 2);
		PlayerHealthLayer->Reload_Texture();
		PlayerHealthLayer->Draw_Layer((6 + Health_Slot_Length) * 6);

		if (this->_Is_Scene_Stop)
		{
			GameTalkLayer->Reload_Texture();
			GameTalkLayer->Draw_Layer();
		}
	}

	if (this->_Game_Status == GAME_START_MENU)
	{
		glBindVertexArray(0);
		glBindVertexArray(_vao[2]);
		glUseProgram(_Insta_RenderingProgram);
		glDrawArraysInstanced(GL_TRIANGLES, 0, 6, 30);
		glBindVertexArray(0);
		glBindVertexArray(_vao[1]);

		StartMenuLayer->Reload_Texture();
		StartMenuLayer->Draw_Layer();
	}

	MiddleLayer->Set_UniformValue(2, static_cast<int>(this->_Middle_Frame));
	MiddleLayer->Set_UniformValue(3, this->_Max_Middle_Frame);

	MiddleLayer->Draw_Layer();

	glBindVertexArray(0);

	glBindVertexArray(_vao[0]);

	glUseProgram(_Fonts_RenderingProgram);

	Font->Bind_FontVAO(_vao[0], _Font_vbo[0]);

	if (this->_Is_Scene_Stop)
	{
		Font->Set_FontColor(glm::vec3(0.3, 0.3f, 0.8f));
		Font->RenderText(L"Hello world.", 180.0f, 100.0f, 1.0f, 1);
		Font->RenderText(L"Press E to continue.", 770.0f, 80.0f, 0.35f, 1);
	}

	Font->Set_FontColor(glm::vec3(0.8, 0.2f, 0.2f));
	if ((this->_Game_Status == GAME_START_MENU) || (this->_Game_Status == GAME_PLAYER_DEAD))
	{
		//std::cout << "Exac :" << IEB->Get_Mouse_Location()._Coord_X << " _ " << IEB->Get_Mouse_Location()._Coord_Y << std::endl;
		if ((IEB->Get_Mouse_Location()._Coord_X > 80) && (IEB->Get_Mouse_Location()._Coord_X < 880) &&
			(IEB->Get_Mouse_Location()._Coord_Y > 450) && (IEB->Get_Mouse_Location()._Coord_Y < 660))
			Font->RenderText(Tips->GetTips(), 70.0f, 250.0f, 0.8f);
		else
			Font->RenderText(Tips->GetTips(), 100.0f, 250.0f, 0.7f);
	}
	else if (this->_Game_Status == GAME_PLAYER_ACTIVE)
	{
		if (Font->Get_Language() == LANGUAGE_CHINESE)
			Font->RenderText(Tips->Get_PlayerCoinName() + L": " + std::to_wstring(Character->Money()->Get_Money()), 800.0f, 28.0f, 0.5f, 1);
		else
			Font->RenderText(Tips->Get_PlayerCoinName() + L": " + std::to_wstring(Character->Money()->Get_Money()), 800.0f, 28.0f, 0.7f, 1);
	}
	if(Steam_Service::Get_InitStatus() == 2)
		Font->RenderText(L"Build Id : " + std::to_wstring(Steam_Service::GetSteamApps()->GetAppBuildId()), 10.0f, 785.0f, 0.25f, 1);
	else
		Font->RenderText(L"Build Id : ERROR", 10.0f, 785.0f, 0.25f, 1);
	if (!Character->Health()->Is_Alive())
		Font->RenderText(Tips->Get_GameOverName(), 280.0f, 650.0f, 1.3f, 2);

	if (VersionFontSize > -800.0f)
	{
		Font->Set_FontColor(glm::vec3(
			static_cast<float>(sin(glfwGetTime())) * 0.5f + 0.5f,
			static_cast<float>(cos(glfwGetTime())) * 0.5f + 0.5f,
			0.5f));
		Font->RenderText(Tips->Get_DisplayVersion() + L" " + wMainVersion + L"." + wSubVersion, VersionFontSize, 10.0f, 1.0f);
	}

	glBindVertexArray(0);
	Last_Status = this->_Game_Status;
}

void OpenGL_Draw::Render_Once(GameStateBase* State)
{
	static InsertEventBase* IEB{ &InsertEventBase::GetInsertBase() };//获取输入事件基类
	static bool OpenGL_Stop_Key{ false };

	static double LastTime{ glfwGetTime() };
	this->_Delta_Time = glfwGetTime() - LastTime;
	LastTime = glfwGetTime();

	if (this->_Is_Init_Need)
	{
		this->_Is_Init_Need = false;
		IEB->RegistEvent(GLFW_KEY_E, &OpenGL_Stop_Key);
	}

	glBindVertexArray(_vao[1]);

	if (!glfwWindowShouldClose(_Main_Window))
	{
		_Current_Status = 0;

		glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

		glBindBuffer(GL_ARRAY_BUFFER, _vbo[0]);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);

		glEnableVertexAttribArray(1);

		glm::mat4 projection{ glm::ortho(0.0f, static_cast<GLfloat>(_Screen_Length._Coord_X), 0.0f, static_cast<GLfloat>(_Screen_Length._Coord_Y)) };
		glUseProgram(this->_Fonts_RenderingProgram);
		glUniformMatrix4fv(4, 1, GL_FALSE, glm::value_ptr(projection));

		if (OpenGL_Stop_Key)
		{
			this->_Is_Scene_Stop = !this->_Is_Scene_Stop;
			OpenGL_Stop_Key = false;
		}

		if (this->_Is_Scene_Stop)
		{
			display(_Main_Window, State);
			glfwSwapBuffers(_Main_Window);
			glfwPollEvents();
			_Current_Status = 1;
			return;
		}

#if _TANXL_OPENGLDRAW_REALTIME_LOCATION_OUTPUT_
		std::cout << "Limit " << State->Get_DataWidth() * this->_Each_Width << " -- "
			<< State->Get_DataHeight() * this->_Each_Height << std::endl;
#endif

		Tanxl_Coord<float> Temp_Move(State->Auto_Adjust(*Character, this->_Delta_Time));

		AdjustPlayerLayer->Set_UniformValue(2, Temp_Move._Coord_X);
		AdjustPlayerLayer->Set_UniformValue(3, Temp_Move._Coord_Y);

		State->Reload_State_Data(this->_PreLoads, this->_StateInfor);
		Update_VertData(this->_StateInfor);
		State->StateMove_Edge_Set(*Character, IEB->Get_Reach_Edge(), this->_Delta_Time, Key_Observer::Get_Speed_Ratio());

		GameStateLayer->Set_UniformValue(4, State->Get_State_Loc()._Coord_X);//State_MoveX
		GameStateLayer->Set_UniformValue(5, State->Get_State_Loc()._Coord_Y);//State_MoveY
		
		GameEventLayer->Set_UniformValue(4, State->Get_State_Loc()._Coord_X);//State_MoveX
		GameEventLayer->Set_UniformValue(5, State->Get_State_Loc()._Coord_Y);//State_MoveY

		//PlayerHealthLayer->Set_UniformValue(15, this->_Texture_Reuse_Slot[10]);//EquipmentA
		//PlayerHealthLayer->Set_UniformValue(16, this->_Texture_Reuse_Slot[11]);//EquipmentB

		glfwPollEvents();

		display(_Main_Window, State);

		glfwSwapBuffers(_Main_Window);

		glBindVertexArray(0);
	}
	else
	{
		glfwTerminate();
		Destroy_Window();
	}
}

void TanxlOD::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

int Motion_Cycle::_SLastMotion_Id = 0;
int Motion_Cycle::_SMotions_Count = 0;

Motion_Cycle::Motion_Cycle(int Motion_Id, OpenGL_Draw* DrawEngine, bool Reverse_Cycle) :
	_Motion_Id(Motion_Id), _Motion_Count(0), _MotionS(), _Reverse_Cycle(Reverse_Cycle),
	_DrawEngine(DrawEngine), _Current_Motion_Id(0), _Idle_Image(), _Internal_Id(_SMotions_Count)
{
	this->_SMotions_Count++;
}

Motion_Cycle::~Motion_Cycle()
{
	std::vector<Motion_Struct*>().swap(this->_MotionS);
}

void Motion_Cycle::Append_Montion_Image(const char* Motion_Image, double Delta_Time)
{
	this->_MotionS.push_back(new Motion_Struct(Motion_Image, Delta_Time));
	this->_Motion_Count++;
}

void Motion_Cycle::Append_Montion_Image(const TanxlOD::TexListInfor TexList)
{
	for (int i{ 0 }; i < TexList.TexSize; ++i)
	{
		this->_MotionS.push_back(new Motion_Struct(TexList.Motion[i]._Image, TexList.Motion[i]._Delta_Time));
		this->_Motion_Count++;
	}
}

void Motion_Cycle::Start_Motion(double Delta_Time)
{
	static double DeltaTime{};

	if (this->_Internal_Id != this->_SLastMotion_Id)
	{
		this->_Current_Motion_Id = 0;
		DeltaTime = 0;
		this->_DrawEngine->Reinit_Texture(this->_Motion_Id, this->_MotionS.at(this->_Current_Motion_Id)->_Image);
	}
	this->_SLastMotion_Id = this->_Internal_Id;

	DeltaTime += Delta_Time;
	this->_Idle_Status = false;
	if (DeltaTime > this->_MotionS.at(this->_Current_Motion_Id)->_Delta_Time)
	{
		DeltaTime = 0;
		if (this->_Reverse_Cycle)
		{
			if (this->_Direction)
			{
				this->_Current_Motion_Id++;
				if (this->_Current_Motion_Id > (this->_Motion_Count - 1))
				{
					this->_Current_Motion_Id--;
					this->_Direction = false;
				}
			}
			else
			{
				this->_Current_Motion_Id--;
				if (this->_Current_Motion_Id < 0)
				{
					this->_Current_Motion_Id++;
					this->_Direction = true;
				}
			}
		}
		else
		{
			this->_Current_Motion_Id++;
			if (this->_Current_Motion_Id > (this->_Motion_Count - 1))
				this->_Current_Motion_Id = 0;
		}
		//this->_DrawEngine->Reinit_Texture(this->_Motion_Id, this->_MotionS.at(this->_Current_Motion_Id)->_Image);
	}
	this->_DrawEngine->Reinit_Texture(this->_Motion_Id, this->_MotionS.at(this->_Current_Motion_Id)->_Image);
	//std::cout << "this->_Motion_Count :" << this->_Current_Motion_Id << " - " << DeltaTime << std::endl;
}

void Motion_Cycle::Set_Idle_Image(const char* Motion_Image)
{
	this->_Idle_Image = Motion_Image;
}

void Motion_Cycle::Idle_Image()//无操作画面
{
	if (this->_Internal_Id != this->_SLastMotion_Id)
	{
		this->_Idle_Status = false;
	}
	this->_SLastMotion_Id = this->_Internal_Id;

	//if (!this->_Idle_Status)
	{
		this->_Idle_Status = true;
		this->_DrawEngine->Reinit_Texture(this->_Motion_Id, this->_Idle_Image);
	}
}

Motion_Struct::Motion_Struct(const char* Image, double Delta_Time) :_Image(Image), _Delta_Time(Delta_Time) {}

GameScene::~GameScene() {};

BaseGameScene::BaseGameScene() :_Layer() {}

void BaseGameScene::DisplayScene()
{
	for (int i{ 0 }; i < this->_Layer.size(); ++i)
		this->_Layer.at(i)->Draw_Layer();
}

MiddleScene::MiddleScene(BaseGameScene* From, BaseGameScene* To, Layer* Middle_Layer) :
	_MiddlePage_Layer_From(From), _MiddlePage_Layer_To(To), _Middle_Layer(Middle_Layer),
	_Max_Middle_Frame(200), _Cur_Middle_Frame(0) {}

void MiddleScene::DisplayScene()
{
	if (this->_Cur_Middle_Frame * 2 < this->_Max_Middle_Frame)
	{
		this->_MiddlePage_Layer_From->DisplayScene();
		this->_Middle_Layer->Draw_Layer();
		this->_MiddlePage_Layer_To->DisplayScene();
	}
	else
	{
		this->_Middle_Layer->Draw_Layer();
		this->_MiddlePage_Layer_To->DisplayScene();
	}
}

void MiddleScene::Set_MaxFrame(int MaxFrame)
{
	if (MaxFrame < 0)//设置错误值时 重置为默认值
		this->_Max_Middle_Frame = 200;
	this->_Max_Middle_Frame = MaxFrame;
}

int Layer::_Layer_Count = 0;

inline Layer::Layer(OpenGL_Draw* DrawEngine) :_DrawEngine(DrawEngine), _Shader_Program(0),
_Coord_Counts(0), _ReuseInfor(), _Layer_Id(_Layer_Count++) {}

inline Layer::Layer(OpenGL_Draw* DrawEngine, const char* VertShader_Program, const char* FragShader_Program, int Coord_Counts) :
	_DrawEngine(DrawEngine), _Coord_Counts(Coord_Counts), _ReuseInfor(), _Layer_Id(_Layer_Count++)
{
	_Shader_Program = OpenGL_Render::createShaderProgram(VertShader_Program, FragShader_Program);
}

inline void Layer::Init_Shader(const char* VertShader_Program, const char* FragShader_Program, int Coord_Counts)
{
	_Coord_Counts = Coord_Counts;
	_Shader_Program = OpenGL_Render::createShaderProgram(VertShader_Program, FragShader_Program);
}

inline void Layer::Set_ReuseTexture(int Shader_Location, const char* Texture)//Init only once
{
	static int Reinit_Textrue_Target{ 5 };
	_ReuseInfor.push_back(new ReuseTextureInfor(Shader_Location, Reinit_Textrue_Target++, Texture));
}

inline void Layer::Set_ReuseTexture(const char* Texture)
{
	static int Reinit_Textrue_Target{ 5 };
	_ReuseInfor.push_back(new ReuseTextureInfor(-1, Reinit_Textrue_Target++, Texture));
}

inline void Layer::Draw_Layer(int Coord_Counts)
{
	glUseProgram(_Shader_Program);
	glDrawArrays(GL_TRIANGLES, 0, Coord_Counts);
}

inline void Layer::Draw_Layer()
{
	glUseProgram(_Shader_Program);
	glDrawArrays(GL_TRIANGLES, 0, _Coord_Counts);
}

inline void Layer::Set_UniformValue(int UniformId, int Value)
{
	glProgramUniform1i(this->_Shader_Program, UniformId, Value);
}

inline void Layer::Set_UniformValue(int UniformId, float Value)
{
	glProgramUniform1f(this->_Shader_Program, UniformId, Value);
}

inline void Layer::Set_UniformValue(const char* UniformName, glm::ivec2& StateData)
{
	GLint StatePos{ glGetUniformLocation(this->_Shader_Program, UniformName) };
	glProgramUniform2iv(this->_Shader_Program, StatePos, 1, glm::value_ptr(StateData));
}

inline void Layer::Set_UniformValue(int UniformId, glm::mat4 Value)
{
	glUniformMatrix4fv(UniformId, 1, GL_FALSE, glm::value_ptr(Value));
}

inline void Layer::Reload_Texture()
{
	for (int i{ 0 }; i < _ReuseInfor.size(); ++i)
	{
		_DrawEngine->Reinit_Texture(_ReuseInfor.at(i)->_ReuseTextureId, _ReuseInfor.at(i)->_ReuseTexture);
		if (_ReuseInfor.at(i)->_ShaderLocation != -1)
			glProgramUniform1i(this->_Shader_Program, _ReuseInfor.at(i)->_ShaderLocation, _ReuseInfor.at(i)->_ReuseTextureId);
	}
}

SLayerId_AndTexture Layer::Get_Layer_Infor()
{
	return SLayerId_AndTexture(this, this->_Layer_Id, static_cast<int>(this->_ReuseInfor.size()));
}

int Layer::Get_Layer_Id() const
{
	return this->_Layer_Id;
}

SLayerId_AndTexture::SLayerId_AndTexture() :
	_Layer(nullptr), _Layer_Id(0), _Texture_Count(0) {}

SLayerId_AndTexture::SLayerId_AndTexture(Layer* CLayer, short Layer_Id, int Texture_Count) :
	_Layer(CLayer), _Layer_Id(Layer_Id), _Texture_Count(Texture_Count) {}

TextureMemoryControl::TextureMemoryControl(int StaticSize, int DynamicSize) :
	_StaticSize(StaticSize), _DynamicSize(DynamicSize),
	_CurStatic(0), _CurDynamic(0), _LayerSize(0), _DynamicTextureS(0)
{
	this->_LayerDynamic = new SLayerId_AndTexture[DynamicSize];
	this->_LayerStatic = new SLayerId_AndTexture[StaticSize];
}

bool TextureMemoryControl::Check_Texture(short Layer_Id) const
{
	for (int i{ 0 }; i < this->_LayerSize; ++i)
		if (this->_LayerDynamic[i]._Layer_Id == Layer_Id)
			return true;
	return false;
}

int TextureMemoryControl::Append_Dynamic_Texture(SLayerId_AndTexture LiaT)
{
	const int Texture_OffSet{ 6 };
	if ((LiaT._Texture_Count + this->_DynamicTextureS) < this->_DynamicSize)
	{
		this->_LayerDynamic[this->_CurDynamic++] = *(new SLayerId_AndTexture(LiaT));
		this->_DynamicTextureS += LiaT._Texture_Count;
		return this->_CurDynamic - 1 + Texture_OffSet;
	}
	else
	{
		int Remove_Count{ 0 };
		for (; Remove_Count < this->_CurDynamic; ++Remove_Count)
		{
			this->_DynamicTextureS -= this->_LayerDynamic[Remove_Count]._Texture_Count;
			delete& this->_LayerDynamic[Remove_Count];
			if ((LiaT._Texture_Count + this->_DynamicTextureS) < this->_DynamicSize)
			{
				this->_LayerDynamic[this->_CurDynamic++] = *(new SLayerId_AndTexture(LiaT));
				this->_DynamicTextureS += LiaT._Texture_Count;
				break;
			}
		}
		for (int i{ 0 }; (i + Remove_Count) < this->_CurDynamic; ++i)
		{
			this->_LayerDynamic[i] = this->_LayerDynamic[Remove_Count + i];
		}
		return this->_CurDynamic - Remove_Count - 1 + Texture_OffSet;
	}
	return -1;
}

int TextureMemoryControl::Append_Static_Texture() const
{
	const int Texture_OffSet{ 6 };
	if ((this->_CurStatic + 1) < this->_StaticSize)
	{
		return this->_CurStatic + Texture_OffSet;
	}
	return -1;
}

void TextureMemoryControl::Init_Static()
{
	for (int i{ 0 }; i < this->_CurStatic; ++i)
	{
		this->_LayerStatic[i]._Layer->Reload_Texture();
	}
}

void TextureMemoryControl::Init_Dynamic()
{
	for (int i{ 0 }; i < this->_CurDynamic; ++i)
	{
		this->_LayerDynamic[i]._Layer->Reload_Texture();
	}
}
