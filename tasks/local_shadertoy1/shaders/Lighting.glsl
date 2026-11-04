vec3 shade(vec3 ro, vec3 rd)
{
  float t = 0.0;
  vec2 hit = vec2(0);

  for (int j = 0; j < 180; ++j)
  {
    hit = scene(ro + rd * t);
    if (hit.x < 0.0008 * max(t, 1.0) || t > 50.0)
      break;

    t += hit.x * 0.85;
  }

  vec3 sky = mix(vec3(0.08, 0.13, 0.23), vec3(0.4, 0.65, 0.85), max(rd.y, 0.0));

  if (t > 50.0)
    return sky;

  vec3 p = ro + rd * t, n = normalAt(p), l = normalize(vec3(-3, 6, 4));
  vec3 albedo = hit.y < 0.5 ? mix(vec3(0.15), vec3(0.28), mod(floor(p.x) + floor(p.z), 2.0))
                            : (hit.y < 1.5 ? vec3(0.08, 0.5, 0.55) : vec3(0.95, 0.35, 0.08));

  float vis = shadow(p + n * 0.004, l);
  float diffuse = max(dot(n, l), 0.0);
  float specular = pow(max(dot(reflect(-l, n), -rd), 0.0), 48.0);

  float ao = 1.0;

  for (int j = 1; j <= 5; ++j)
  {
    float h = float(j) * 0.08;
    ao -= max(h - scene(p + n * h).x, 0.0) * 0.35;
  }

  vec3 color = albedo * (0.16 * clamp(ao, 0.0, 1.0) + 1.4 * diffuse * vis) +
    vec3(0.9, 0.85, 0.7) * specular * vis;
  return mix(color, sky, 1.0 - exp(-0.018 * t));
}
