// Polygon offset, GL 3.3 core 3.6.4 / 4.6 14.6.2: o = m*factor + r*units
// is added to window z. m is max(|dz/dx|, |dz/dy|) of that window depth.
// A positive factor increases window z. glDepthRange does not flip the sign.
//
// The golden is that picture. Current code does not draw it.
//
// Left: glDepthRange(1, 0). A sloped triangle is drawn red, then again green
// with factor 1. The green window z must be larger, so GL_LESS keeps the red.
// Today the offset is added in NDC and the reversed map flips it, so green wins.
//
// Right: a blue quad, then a yellow triangle with a vertical edge and a real
// dz, factor 1. The slope must stay finite and the yellow triangle stays
// behind the blue. Today that edge divides by zero, the offset is inf, and
// yellow comes out in front.

void polygon_offset(int argc, char** argv, void* data)
{
	PGL_UNUSED(argc);
	PGL_UNUSED(argv);
	PGL_UNUSED(data);

	float pts[] = {
		// 0: sloped, no shared x or y
		-0.85f, -0.55f, -0.25f,
		-0.15f, -0.35f,  0.35f,
		-0.45f,  0.65f,  0.05f,

		// 3: right quad, closer than the yellow triangle (two CCW tris)
		 0.15f, -0.70f, -0.40f,
		 0.90f, -0.70f, -0.40f,
		 0.90f,  0.70f, -0.40f,

		 0.15f, -0.70f, -0.40f,
		 0.90f,  0.70f, -0.40f,
		 0.15f,  0.70f, -0.40f,

		// 9: vertical edge at x = 0.35, dz != 0
		 0.35f, -0.45f,  0.15f,
		 0.75f,  0.05f,  0.25f,
		 0.35f,  0.45f,  0.55f,
	};

	pgl_uniforms u;
	GLuint std_shaders[PGL_NUM_SHADERS];
	GLuint buf;

	glGenBuffers(1, &buf);
	glBindBuffer(GL_ARRAY_BUFFER, buf);
	glBufferData(GL_ARRAY_BUFFER, sizeof(pts), pts, GL_STATIC_DRAW);
	glEnableVertexAttribArray(PGL_ATTR_VERT);
	glVertexAttribPointer(PGL_ATTR_VERT, 3, GL_FLOAT, GL_FALSE, 0, 0);

	pgl_init_std_shaders(std_shaders);
	glUseProgram(std_shaders[PGL_SHADER_IDENTITY]);
	pglSetUniform(&u);

	glDisable(GL_CULL_FACE);
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glClearColor(0.15f, 0.15f, 0.15f, 1.f);
	glClearDepth(1.f);
	glDepthRange(1.f, 0.f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	u.color = (vec4){ 1.f, 0.f, 0.f, 1.f };
	glDisable(GL_POLYGON_OFFSET_FILL);
	glDrawArrays(GL_TRIANGLES, 0, 3);

	u.color = (vec4){ 0.f, 1.f, 0.f, 1.f };
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(1.f, 0.f);
	glDrawArrays(GL_TRIANGLES, 0, 3);

	glDepthRange(0.f, 1.f);
	glDisable(GL_POLYGON_OFFSET_FILL);
	u.color = (vec4){ 0.f, 0.f, 1.f, 1.f };
	glDrawArrays(GL_TRIANGLES, 3, 6);

	u.color = (vec4){ 1.f, 1.f, 0.f, 1.f };
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(1.f, 0.f);
	glDrawArrays(GL_TRIANGLES, 9, 3);
}
