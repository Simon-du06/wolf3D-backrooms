uniform sampler2D floorTexture;
uniform sampler2D ceilingTexture;
uniform vec2 screenSize;
uniform vec2 playerPos;
uniform float playerAngle;
uniform float fov;
uniform vec2 floorTexSize;
uniform vec2 ceilingTexSize;
uniform float textureScale;

void calculateRayDirections(out vec2 rayDirLeft, out vec2 rayDirRight)
{
    rayDirLeft = vec2(
        cos(playerAngle - fov / 2.0),
        sin(playerAngle - fov / 2.0)
    );
    
    rayDirRight = vec2(
        cos(playerAngle + fov / 2.0),
        sin(playerAngle + fov / 2.0)
    );
}

vec2 calculateFloorPosition(bool isFloor, vec2 rayDirLeft, vec2 rayDirRight)
{
    float halfHeight = screenSize.y / 2.0;
    float rowDistance;
    float verticalPos = gl_FragCoord.y - halfHeight;
    float rowDistanceFactor = 0.5;
    vec2 floorStep;
    
    if (isFloor) {
        rowDistance = halfHeight / verticalPos * rowDistanceFactor;
    } else {
        rowDistance = halfHeight / -verticalPos * rowDistanceFactor;
    }
    floorStep = vec2(
        rowDistance * (rayDirRight.x - rayDirLeft.x) / screenSize.x,
        rowDistance * (rayDirRight.y - rayDirLeft.y) / screenSize.x
    );
    return vec2(
        playerPos.x / 64.0 + rowDistance * rayDirLeft.x + gl_FragCoord.x * floorStep.x,
        playerPos.y / 64.0 + rowDistance * rayDirLeft.y + gl_FragCoord.x * floorStep.y
    );
}

vec4 sampleTextureForSurface(bool isFloor, vec2 floor)
{
    ivec2 cell = ivec2(int(floor.x), int(floor.y));
    vec2 texSize = isFloor ? floorTexSize : ceilingTexSize;
    vec2 texCoord = vec2(
        (floor.x - float(cell.x)) * texSize.x * textureScale,
        (floor.y - float(cell.y)) * texSize.y * textureScale
    );
    
    if (isFloor) {
        return texture2D(ceilingTexture, texCoord / floorTexSize);
    } else {
        return texture2D(floorTexture, texCoord / ceilingTexSize);
    }
}

void main()
{
    bool isFloor = gl_FragCoord.y > screenSize.y / 2.0;
    
    vec2 rayDirLeft, rayDirRight;
    calculateRayDirections(rayDirLeft, rayDirRight);
    
    vec2 floor = calculateFloorPosition(isFloor, rayDirLeft, rayDirRight);
    gl_FragColor = sampleTextureForSurface(isFloor, floor);
}
