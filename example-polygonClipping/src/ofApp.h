#pragma once

#include "ofMain.h"
#include "ofxClipper2.h"

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();

	void keyPressed(int key);
	void mouseMoved(int x, int y);
	void mouseDragged(int x, int y, int button);

	ofxClipper2::PathsD subject;
	ofxClipper2::PathsD clip;
	ofxClipper2::PathsD solution;

	ofxClipper2::ClipBooleanOp currentOp = ofxClipper2::ClipBooleanOp::Intersection;

	float clipRotation = 0.f;
	glm::vec2 clipCenter { 512.f, 384.f };
};
