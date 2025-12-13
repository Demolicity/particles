

uniform vec2 u_resolution;
uniform float u_time;
uniform vec2 u_mouse;

uniform vec3 u_offset;
uniform vec3 u_amplitude;
uniform vec3 u_frequency;
uniform vec3 u_phase;

// Simplex 2D noise
vec3 permute(vec3 x) { return mod(((x*34.0)+1.0)*x, 289.0); }

float snoise(vec2 v){
    const vec4 C = vec4(0.211324865405187, 0.366025403784439,
    -0.577350269189626, 0.024390243902439);
    vec2 i  = floor(v + dot(v, C.yy) );
    vec2 x0 = v -   i + dot(i, C.xx);
    vec2 i1;
    i1 = (x0.x > x0.y) ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
    vec4 x12 = x0.xyxy + C.xxzz;
    x12.xy -= i1;
    i = mod(i, 289.0);
    vec3 p = permute( permute( i.y + vec3(0.0, i1.y, 1.0 ))
    + i.x + vec3(0.0, i1.x, 1.0 ));
    vec3 m = max(0.5 - vec3(dot(x0,x0), dot(x12.xy,x12.xy), dot(x12.zw,x12.zw)), 0.0);
    m = m*m ;
    m = m*m ;
    vec3 x = 2.0 * fract(p * C.www) - 1.0;
    vec3 h = abs(x) - 0.5;
    vec3 ox = floor(x + 0.5);
    vec3 a0 = x - ox;
    m *= 1.79284291400159 - 0.85373472095314 * ( a0*a0 + h*h );
    vec3 g;
    g.x  = a0.x  * x0.x  + h.x  * x0.y;
    g.yz = a0.yz * x12.xz + h.yz * x12.yw;
    return 130.0 * dot(m, g);
}

void main() {
    // Get UV from the Vertex Array (set in Particle.cpp)
    vec2 st = gl_TexCoord[0].xy;

    vec2 mouse = u_mouse.xy / u_resolution;

    // Generate noise pattern
    float n = snoise(st * 3.0 + vec2(0.0, u_time * 0.5));

    // Create lines/waves
    float lines = cos((st.x + n * 0.2 + mouse.x) * 10.0 + u_time);
    // Calculate Cosine Palette Color
    // Formula: color = offset + amp * cos(freq * t + phase)
    // lines value (or similar) as the 't' input for the palette
    float t_val = lines * 0.5 + 0.5; // Map -1..1 to 0..1
    vec3 paletteColor = u_offset + u_amplitude * cos(6.28318 * (u_frequency * t_val + u_phase));
    // Clamp to valid color range
    paletteColor = clamp(paletteColor, 0.0, 1.0);


    // Color mixing - boosted saturation
//    vec3 colorA = vec3(0.9, 0.1, 0.6); // Vibrant Pink
//    vec3 colorB = vec3(0.5, 0.2, 0.9); // Vibrant Purple
//    vec3 finalColor = mix(colorA, colorB, t);
    // Simple bounce/pulse approximation
//    float t = lines * 0.5 + 0.5;
//    t = smoothstep(0.0, 1.0, t);


    vec3 finalColor = paletteColor;
    // Add a circular fade out so square particles look round/soft
    vec2 centerDist = st - 0.5;
    float alpha = 1.0 - smoothstep(0.4, 0.5, length(centerDist));

    // Apply vertex color (which is now White, so it won't darken the result)
    gl_FragColor = vec4(finalColor, alpha) * gl_Color;
}