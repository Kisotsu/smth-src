uniform sampler2D texture;
uniform vec2 playerPos;
uniform float radius;
uniform vec2 mapSize;

void main()
{
    vec2 fragPos = gl_FragCoord.xy;
    fragPos.y = mapSize.y - fragPos.y;

    float dist = distance(fragPos, playerPos);

    float alpha = 1.0 - smoothstep(radius * 0.7, radius, dist);

    vec2 uv = gl_TexCoord[0].xy;
    vec4 color = texture2D(texture, uv);

    color.rgb *= clamp(alpha, 0.0, 1.0);
    color.a = 1.0;

    gl_FragColor = color;
}
