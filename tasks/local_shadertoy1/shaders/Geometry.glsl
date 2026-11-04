float sdBox(vec3 p, vec3 b)
{
  vec3 q = abs(p) - b;
  return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}

vec2 scene(vec3 p)
{
  float a = 0.25 * iTime;
  vec3 q = p - vec3(0, 1.3, 0);
  q.xz = mat2(cos(a), -sin(a), sin(a), cos(a)) * q.xz;

  float frame = max(sdBox(q, vec3(0.85)), -sdBox(q, vec3(0.68)));
  float holes = min(
    sdBox(q, vec3(1.1, 0.43, 0.43)),
    min(sdBox(q, vec3(0.43, 1.1, 0.43)), sdBox(q, vec3(0.43, 0.43, 1.1))));
  frame = max(frame, -holes);

  float orb = length(q) - 0.5;
  vec2 object = frame < orb ? vec2(frame, 1) : vec2(orb, 2);

  return object.x < p.y ? object : vec2(p.y, 0);
}

vec3 normalAt(vec3 p)
{
  vec2 e = vec2(0.001, 0);

  return normalize(vec3(
    scene(p + e.xyy).x - scene(p - e.xyy).x,
    scene(p + e.yxy).x - scene(p - e.yxy).x,
    scene(p + e.yyx).x - scene(p - e.yyx).x));
}

float shadow(vec3 p, vec3 l)
{
  float result = 1.0, t = 0.02;

  for (int j = 0; j < 64; ++j)
  {
    float h = scene(p + l * t).x;
    result = min(result, 12.0 * h / t);

    t += clamp(h, 0.01, 0.3);
    if (h < 0.001 || t > 12.0)
      break;
  }

  return clamp(result, 0.0, 1.0);
}
