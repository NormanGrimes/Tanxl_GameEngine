//_VERSION_0_8_ UPDATE LOG
// LAST_UPDATE 2024-02-05 09:52
// 增加四个统一变量用于指定纹理
// 移除四号着色器相关功能

#version 430

#define STATE_01_LAYER 0.5f

#define TEXTURE_OFFSET 5

layout (location = 1) in vec2 texCoord;

layout (location = 2) uniform int SHeight;
layout (location = 3) uniform int SWidth;

layout (location = 4) uniform float StateMoveX;
layout (location = 5) uniform float StateMoveY;

layout (location = 6) uniform int PreLoads;

uniform ivec2 Infor[400];

out vec4 vs_color;
out vec2 tc;
flat out int Cube;

void main(void)
{
	tc = texCoord;
	
	float Height = 1.0f / SHeight; // 每个独立方块的高度
	float Width  = 1.0f / SWidth;  // 每个独立方块的宽度

	int counts = 0;
	int VertexId = 0;
	int State_Datas = (SHeight + PreLoads * 2) * (SWidth + PreLoads * 2) ;

	float WidthMove  = -(SWidth + PreLoads - 1) * Width;
	float HeightMove = (SHeight + PreLoads - 1) * Height;

	for(VertexId = 0; VertexId < State_Datas; ++VertexId)//MAP LAYER 0.3f
	{
		if      (gl_VertexID == VertexId * 6 + 0) 
		{
			gl_Position = vec4( -Width + WidthMove + StateMoveX, -Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}
		else if (gl_VertexID == VertexId * 6 + 1) 
		{
			gl_Position = vec4(  Width + WidthMove + StateMoveX, -Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}
		else if (gl_VertexID == VertexId * 6 + 2) 
		{
			gl_Position = vec4( -Width + WidthMove + StateMoveX,  Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}
		else if (gl_VertexID == VertexId * 6 + 3) 
		{
			gl_Position = vec4(  Width + WidthMove + StateMoveX, -Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}
		else if (gl_VertexID == VertexId * 6 + 4) 
		{
			gl_Position = vec4(  Width + WidthMove + StateMoveX,  Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}
		else if (gl_VertexID == VertexId * 6 + 5) 
		{
			gl_Position = vec4( -Width + WidthMove + StateMoveX,  Height + HeightMove + StateMoveY, STATE_01_LAYER, 1.0f);
			Cube = int(Infor[VertexId].x) + TEXTURE_OFFSET;
		}

		WidthMove += (Width * 2);
		counts++;
		if(counts == SWidth + PreLoads * 2)
		{
			counts = 0;
			WidthMove = -(SWidth + PreLoads - 1) * Width;
			HeightMove -= (Height * 2);
		}
	}
}