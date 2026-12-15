uniform sampler2D texture;
uniform vec2 u_resolution;
uniform vec4 u_mouse;

float character(int n, vec2 p)
{
    p = floor(p * vec2(-4.0, 4.0) + 2.5);

    if (p.x >= 0.0 && p.x <= 4.0 && p.y >= 0.0 && p.y <= 4.0)
    {
        int a = int(round(p.x) + 5.0 * round(p.y));
        if (((n >> a) & 1) == 1)
            return 1.0;
    }
    return 0.0;
}

void main()
{
    vec2 pix = gl_TexCoord[0].xy * u_resolution;


    vec3 col = texture2D(
        texture,
        floor(pix / 8.0) * 8.0 / u_resolution
    ).rgb;

    float gray = dot(col, vec3(0.3, 0.59, 0.11));

    int n = 4096;

    if (gray > 0.1) n = 65600;
    if (gray > 0.2) n = 163153;
    if (gray > 0.3) n = 15255086;
    if (gray > 0.4) n = 13121101;
    if (gray > 0.5) n = 15252014;
    if (gray > 0.6) n = 13195790;
    if (gray > 0.7) n = 11512810;

    vec2 p = mod(pix / 4.0, 2.0) - vec2(1.0);

    if (u_mouse.z > 0.5)
        col = vec3(character(n, p));
    else
        col *= character(n, p);

    gl_FragColor = vec4(col, 1.0);
}
