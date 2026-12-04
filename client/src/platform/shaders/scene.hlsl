struct VertexOut {
    float4 position : SV_Position;
    float3 color : TEXCOORD0;
};

VertexOut vertex_main(float3 position : TEXCOORD0, float3 color : TEXCOORD1)
{
    VertexOut output;
    // Fixed orthographic basis, world Y up, depth increases away from viewer.
    float x = dot(position, float3(0.8660254, 0, -0.5));
    float y = dot(position, float3(0.35, 0.7141428, 0.6062178));
    float z = dot(position, float3(0.3570714, -0.7, 0.6184658));
    output.position = float4(x / 4.4, (y - 0.40) / 2.475, 0.5 + z * 0.08, 1);
    output.color = color;
    return output;
}

float4 fragment_main(VertexOut input) : SV_Target0
{
    return float4(input.color, 1);
}
