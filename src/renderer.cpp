/*
 *  Data Tree GL
 *
 *  Copyright (C) 2027 Harlan Murphy
 *  Orbis Software - orbisoftware@gmail.com
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "renderer.hpp"
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

namespace mindmap {
namespace {
Renderer *active_renderer = nullptr;
float yaw = 0.f, pitch = 18.f, distance = 62.f;
float pan_x = 0.f, pan_y = 0.f;
int previous_x = 0, previous_y = 0;
enum class DragMode {
	None, Rotate, Pan
};
DragMode drag_mode = DragMode::None;

void bitmapText(const std::string &text, const Vec3 &p) {
	glRasterPos3f(p.x, p.y, p.z);
	for (std::string::const_iterator it = text.begin(); it != text.end(); ++it)
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,
				static_cast<unsigned char>(*it));
}

void drawTaperedCylinder(const Vec3 &base, const Vec3 &tip, float base_radius,
		float tip_radius) {
	const float dx = tip.x - base.x, dy = tip.y - base.y, dz = tip.z - base.z;
	const float length = std::sqrt(dx * dx + dy * dy + dz * dz);
	if (length < 0.0001f)
		return;
	const float axis_x = -dy, axis_y = dx;
	const float angle = std::acos(std::max(-1.f, std::min(1.f, dz / length)))
			* 180.f / 3.14159265358979323846f;
	GLUquadric *quadric = gluNewQuadric();
	if (!quadric)
		return;
	glPushMatrix();
	glTranslatef(base.x, base.y, base.z);
	if (std::fabs(axis_x) > 0.0001f || std::fabs(axis_y) > 0.0001f)
		glRotatef(angle, axis_x, axis_y, 0.f);
	gluQuadricNormals(quadric, GLU_SMOOTH);
	gluCylinder(quadric, base_radius, tip_radius, length, 10, 1);
	// Close both ends; adjacent segment caps prevent visible gaps at direction changes.
	gluDisk(quadric, 0.0, base_radius, 10, 1);
	glTranslatef(0.f, 0.f, length);
	gluDisk(quadric, 0.0, tip_radius, 10, 1);
	glPopMatrix();
	gluDeleteQuadric(quadric);
}

void drawTree(const Node &node) {
	for (const auto &child : node.children) {
		if (active_renderer->taperedBranches()) {
			const GLfloat green[] = { .05f, .55f, .12f, 1.f };
			glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, green);
		} else
			glColor3f(.2f, .85f, .55f);
		if (active_renderer->taperedBranches()) {
			Vec3 base = node.position;
			const std::size_t segment_count = child->branch_segments.size();
			for (std::size_t i = 0; i < segment_count; ++i) {
				const float first = static_cast<float>(i)
						/ static_cast<float>(segment_count);
				const float last = static_cast<float>(i + 1u)
						/ static_cast<float>(segment_count);
				const float base_radius = node.branch_radius
						+ (child->branch_radius - node.branch_radius) * first;
				const float tip_radius = node.branch_radius
						+ (child->branch_radius - node.branch_radius) * last;
				drawTaperedCylinder(base, child->branch_segments[i],
						base_radius, tip_radius);
				if (i + 1u < segment_count) {
					glPushMatrix();
					glTranslatef(child->branch_segments[i].x,
							child->branch_segments[i].y,
							child->branch_segments[i].z);
					glutSolidSphere(tip_radius * 1.06f, 10, 8);
					glPopMatrix();
				}
				base = child->branch_segments[i];
			}
		} else {
			glLineWidth(1.5f);
			glBegin(GL_LINES);
			glVertex3f(node.position.x, node.position.y, node.position.z);
			glVertex3f(child->position.x, child->position.y, child->position.z);
			glEnd();
		}
		drawTree(*child);
	}
	glDisable(GL_LIGHTING);
	glPointSize(node.isLeaf() ? 5.f : 7.f);
	glColor3f(1.f, 1.f, 1.f);
	glBegin(GL_POINTS);
	glVertex3f(node.position.x, node.position.y, node.position.z);
	glEnd();
	if (node.isLeaf() || node.depth == 0)
		bitmapText(node.text, node.position);
	glEnable(GL_LIGHTING);
}
void display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	glTranslatef(pan_x, pan_y, -distance);
	glRotatef(pitch, 1.f, 0.f, 0.f);
	glRotatef(yaw, 0.f, 1.f, 0.f);
	const Node &root = active_renderer->root();
	if (active_renderer->taperedBranches() && root.has_trunk) {
		const GLfloat trunk_green[] = { .04f, .42f, .08f, 1.f };
		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, trunk_green);
		drawTaperedCylinder(root.trunk_base, root.position,
				root.branch_radius * 1.45f, root.branch_radius);
	}
	drawTree(root);
	glutSwapBuffers();
}
void reshape(int w, int h) {
	h = std::max(h, 1);
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45., double(w) / h, .1, 1000.);
	glMatrixMode(GL_MODELVIEW);
}
void keyboard(unsigned char key, int, int) {
	if (key == 27 || key == 'q')
		std::exit(EXIT_SUCCESS);
	if (key == '+' || key == '=')
		distance = std::max(2.f, distance - 3.f);
	if (key == '-')
		distance += 3.f;
	glutPostRedisplay();
}
void mouse(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON || button == GLUT_MIDDLE_BUTTON) {
		if (state == GLUT_DOWN) {
			drag_mode =
					button == GLUT_LEFT_BUTTON ?
							DragMode::Rotate : DragMode::Pan;
			previous_x = x;
			previous_y = y;
		} else
			drag_mode = DragMode::None;
	}
	if (button == 3)
		distance = std::max(2.f, distance - 2.f);
	if (button == 4)
		distance += 2.f;
	glutPostRedisplay();
}
void motion(int x, int y) {
	if (drag_mode == DragMode::None)
		return;
	const int dx = x - previous_x, dy = y - previous_y;
	if (drag_mode == DragMode::Rotate) {
		yaw += .4f * dx;
		pitch += .4f * dy;
	} else {
		const float pan_scale = distance * .0018f;
		pan_x += dx * pan_scale;
		pan_y -= dy * pan_scale;
	}
	previous_x = x;
	previous_y = y;
	glutPostRedisplay();
}
}

bool Renderer::taperedBranches() const noexcept {
	return tapered_branches_;
}
void Renderer::run(int argc, char **argv, const std::string &window_title) {
	active_renderer = this;
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1024, 800);
	glutCreateWindow(window_title.c_str());
	glClearColor(.025f, .05f, .09f, 1.f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_POINT_SMOOTH);
	const GLfloat ambient[] = { .18f, .18f, .18f, 1.f };
	const GLfloat diffuse[] = { .95f, .95f, .95f, 1.f };
	const GLfloat direction[] = { -.4f, -.5f, 1.f, 0.f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_POSITION, direction);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyboard);
	glutMouseFunc(mouse);
	glutMotionFunc(motion);
	glutMainLoop();
}
} // namespace mindmap
