uniform vec2 iResolution;
uniform bool is_on;
uniform float iTime;
uniform int life;

float hash(vec2 p){
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

bool shouldFlickerOff(float time) {
    return mod(time, 45.0) < 0.1 || (sin(time * 2.7) > 0.97 && sin(time * 7.3) > 0.97);
}

vec2 calculateMovingCenter(vec2 resolution, float time) {
    vec2 center = resolution.xy * 0.5;

    center.x += sin(time * 5.0) * (resolution.x * 0.01) * 4.0;
    center.y += cos(time * 4.0) * (resolution.y * 0.01) * 4.0;
    return center;
}

float calculateBrightness(vec2 fragCoord, vec2 center, float radius) {
    float dist = length(fragCoord - center);
    float hotspot = radius * 0.3;
    float falloff = radius;
    float brightness;

    if (dist < hotspot) {
        return 1.0;
    } else {
        brightness = 1.0 - smoothstep(hotspot, falloff, dist);
        return pow(brightness, 1.5);
    }
}

float calculateFlicker(float time) {
    float flicker = 0.92 + 0.08 * sin(time * 8.3);

    flicker *= 0.95 + 0.05 * sin(time * 17.1);
    if (sin(time * 3.0) > 0.95) {
        flicker *= 0.7 + 0.3 * sin(time * 40.0);
    }
    return flicker;
}

vec3 brightnessToColor(float brightness) {
    float redValue = brightness * 1.0;
    float greenValue = brightness * 1.0;
    float blueValue = brightness * 1.0;
    
    return vec3(redValue, greenValue, blueValue);
}

vec3 on(vec2 iResolution, vec2 fragCoord, float time) {
    vec2 center = calculateMovingCenter(iResolution, time);
    float radius = min(iResolution.x, iResolution.y) * 0.65;
    float brightness = calculateBrightness(fragCoord, center, radius);
    float flicker = calculateFlicker(time);
    
    brightness *= flicker;
    return brightnessToColor(brightness);
}

vec3 off(vec2 fragCoord) {
    return vec3(0.1, 0.1, 0.14) * 2.0;
}

void main() {
    vec2 fragCoord = gl_FragCoord.xy;
    vec2 uv = fragCoord/iResolution.xy;
    vec3 color = vec3(0.0);

    if (!is_on) {
        color = off(fragCoord);
    } else {
        if (shouldFlickerOff(iTime)) {
            color = off(fragCoord);
        } else {
            color = on(iResolution, fragCoord, iTime) + off(fragCoord);
        }
    }
    uv = floor(uv * 500.0) / 500.0;
    color.yz = color.yz - hash(uv + 0.1) * (pow(1.0/(float(life) * 0.075), 1.0) - 0.1);
    gl_FragColor = vec4(color * 1.2, 1.0);
}
