#version 460

layout(set = 3, binding = 0, std140) uniform type_Constants
{
    float color_scale;
} Constants;

layout(set = 2, binding = 0) uniform texture2D u_texture;
layout(set = 2, binding = 0) uniform sampler u_sampler;

layout(location = 0) in vec4 in_var_COLOR0;
layout(location = 1) in vec2 in_var_TEXCOORD0;
// Determines the  final pixel color
layout(location = 0) out vec4 outColor;

void main()
{
    // vec3 _43 = vec4(texture(sampler2D(u_texture, u_sampler), in_var_TEXCOORD0).xyz, 1.0).xyz * Constants.color_scale;
    vec4 textureColor = texture(sampler2D(u_texture, u_sampler), in_var_TEXCOORD0);
    float constant =   Constants.color_scale;
    //            ( the texture color * color_state, alpha value)
    outColor = vec4(textureColor.rgb * constant, 1.0f);
}
