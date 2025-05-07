uniform vec2 iResolution;
uniform bool is_on;

vec3 on(vec2 iResolution, vec2 fragCoord) {
    vec2 center = iResolution.xy * 0.5;
    float dist = length(fragCoord - center);
    float radius = min(iResolution.x, iResolution.y) * 0.8;
    float brightness = 1.0 - smoothstep(0.0, radius, dist);
    float darkness = 0.1;

    brightness = pow(brightness, 2.0);
    return vec3(mix(darkness, 1.0, brightness));
}

vec3 off(vec2 fragCoord) {
    return vec3(0.2);
}

void main() {
    vec2 fragCoord = gl_FragCoord.xy;
    
    vec3 color = is_on ? on(iResolution, fragCoord) : off(fragCoord);
    gl_FragColor = vec4(color, 1.0);
}
