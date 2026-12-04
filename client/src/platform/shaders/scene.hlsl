struct VertexOut {
    float4 position : SV_Position;
    float3 color : TEXCOORD0;
};

cbuffer Camera : register(b0, space1) {
    column_major float4x4 view_projection;
};

VertexOut vertex_main(float3 position : TEXCOORD0, float3 color : TEXCOORD1)
{
    VertexOut output;
    output.position = mul(view_projection, float4(position, 1));
    output.color = color;
    return output;
}

float4 fragment_main(VertexOut input) : SV_Target0
{
    return float4(input.color, 1);
}
