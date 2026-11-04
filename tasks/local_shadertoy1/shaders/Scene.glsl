#include "Geometry.glsl"
#include "Lighting.glsl"

void mainImage(out vec4 fragColor, in vec2 fragCoord)
{
  vec2 uv = (fragCoord * 2.0 - iResolution.xy) / iResolution.y;
  float azimuth = iMouse.z > 0.0 ? 6.2831853 * iMouse.x / iResolution.x : 0.45;
  vec3 ro = vec3(4.8 * sin(azimuth), 2.7, 4.8 * cos(azimuth));

  vec3 forward = normalize(vec3(0, 1.1, 0) - ro);
  vec3 right = normalize(cross(forward, vec3(0, 1, 0)));
  vec3 up = cross(right, forward);

  vec3 color = shade(ro, normalize(forward * 1.8 + right * uv.x + up * uv.y));
  fragColor = vec4(pow(color / (1.0 + color), vec3(1.0 / 2.2)), 1);
}
