uniform vec2 iResolution;
uniform bool is_on;
uniform float iTime;

vec3 on(vec2 iResolution, vec2 fragCoord, float time) {
    vec2 center = iResolution.xy * 0.5;
    
    center.x += sin(time * 5.0) * (iResolution.x * 0.01) * 1.0;
    center.y += cos(time * 4.0) * (iResolution.y * 0.01) * 1.0;
    
    float dist = length(fragCoord - center);
    float radius = min(iResolution.x, iResolution.y) * 0.65;
    
    float hotspot = radius * 0.3;
    float falloff = radius;
    
    float brightness;
    if (dist < hotspot) {
        brightness = 1.0;
    } else {
        brightness = 1.0 - smoothstep(hotspot, falloff, dist);
        brightness = pow(brightness, 1.5);
    }
    
    float flicker = 0.92 + 0.08 * sin(time * 8.3);
    flicker *= 0.95 + 0.05 * sin(time * 17.1);
    
    if (sin(time * 3.0) > 0.95) {
        flicker *= 0.7 + 0.3 * sin(time * 40.0);
    }
    
    brightness *= flicker;
    
    float redValue = brightness * 1.0;
    float greenValue = brightness * 0.98;
    float blueValue = brightness * 0.8;
    
    return vec3(redValue, greenValue, blueValue);
}

vec3 off(vec2 fragCoord) {
    return vec3(0.1, 0.1, 0.14);
}

void main() {
    vec2 fragCoord = gl_FragCoord.xy;
    vec3 color = vec3(0.0);

    if (!is_on) {
        color = off(fragCoord);
    } else {
        if (mod(iTime, 45.0) < 0.1 || (sin(iTime * 2.7) > 0.97 && sin(iTime * 7.3) > 0.97)) {
            color = off(fragCoord);
        } else {
            color = on(iResolution, fragCoord, iTime) + off(fragCoord);
        }
    }
    
    gl_FragColor = vec4(color, 1.0);
}