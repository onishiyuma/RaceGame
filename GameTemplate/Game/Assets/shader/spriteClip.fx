cbuffer cb : register(b0)
{
	float4x4 mvp;
	float4 mulColor;
};

cbuffer clipData : register(b1)
{
	float4 clipCircle;
};

struct VSInput
{
	float4 pos : POSITION;
	float2 uv : TEXCOORD0;
};

struct PSInput
{
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
};

Texture2D<float4> colorTexture : register(t0);
sampler Sampler : register(s0);

PSInput VSMain(VSInput In)
{
	PSInput psIn;
	psIn.pos = mul(mvp, In.pos);
	psIn.uv = In.uv;
	return psIn;
}

float4 PSMain(PSInput In) : SV_Target0
{
	float2 delta = In.pos.xy - clipCircle.xy;
	clip(clipCircle.z * clipCircle.z - dot(delta, delta));

	return colorTexture.Sample(Sampler, In.uv) * mulColor;
}
