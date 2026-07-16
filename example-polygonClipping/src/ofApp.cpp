#include "ofApp.h"

using namespace ofxClipper2;

static PathD makeStarPath(float cx, float cy, float outerRadius, float innerRadius, int tips) {
	const int nPoints = tips * 2;
	const float angleStep = glm::two_pi<float>() / static_cast<float>(nPoints);
	float angle = -glm::half_pi<float>();

	PathD path;
	path.reserve(nPoints);
	for (int i = 0; i < nPoints; ++i) {
		const float radius = (i % 2 == 0) ? outerRadius : innerRadius;
		path.emplace_back(cx + radius * std::cos(angle), cy + radius * std::sin(angle));
		angle += angleStep;
	}
	return path;
}

static std::string opName(ClipBooleanOp op) {
	switch (op) {
		case ClipBooleanOp::Intersection: return "Intersection";
		case ClipBooleanOp::Union: return "Union";
		case ClipBooleanOp::Difference: return "Difference";
		case ClipBooleanOp::Xor: return "Xor";
	}
	return "Unknown";
}

static void rebuildClip(PathsD& clipPaths, const glm::vec2& center, float rotation) {
	clipPaths.clear();
	PathD star = makeStarPath(center.x, center.y, 180.f, 70.f, 5);

	const float radians = glm::radians(rotation);
	const float cosA = std::cos(radians);
	const float sinA = std::sin(radians);

	for (auto& pt : star) {
		const float dx = static_cast<float>(pt.x) - center.x;
		const float dy = static_cast<float>(pt.y) - center.y;
		pt.x = center.x + dx * cosA - dy * sinA;
		pt.y = center.y + dx * sinA + dy * cosA;
	}

	clipPaths.push_back(star);
}

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetWindowTitle("ofxClipper2 :: example-polygonClipping");
	ofBackground(30);
	ofEnableAlphaBlending();

	subject.push_back(makeStarPath(420.f, 384.f, 200.f, 80.f, 5));
	rebuildClip(clip, clipCenter, clipRotation);
	solution = booleanOp(currentOp, subject, clip);
}

//--------------------------------------------------------------
void ofApp::update() {
	rebuildClip(clip, clipCenter, clipRotation);
	solution = booleanOp(currentOp, subject, clip);
}

//--------------------------------------------------------------
void ofApp::draw() {
	ofNoFill();
	ofSetLineWidth(2);

	ofSetColor(100, 180, 255, 180);
	drawPathsD(subject);

	ofSetColor(255, 140, 80, 180);
	drawPathsD(clip);

	ofFill();
	ofSetColor(120, 255, 160, 220);
	drawPathsD(solution);

	ofSetColor(255);
	std::string help =
		"ofxClipper2 polygon clipping demo\n"
		"Operation: " + opName(currentOp) + "\n"
		"Keys: [1] Intersection  [2] Union  [3] Difference  [4] Xor\n"
		"Drag mouse to rotate the clip polygon";
	ofDrawBitmapStringHighlight(help, 20, 20);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	switch (key) {
		case '1': currentOp = ClipBooleanOp::Intersection; break;
		case '2': currentOp = ClipBooleanOp::Union; break;
		case '3': currentOp = ClipBooleanOp::Difference; break;
		case '4': currentOp = ClipBooleanOp::Xor; break;
	}
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {
	if (ofGetMousePressed()) {
		clipRotation = (x - clipCenter.x) * 0.5f;
	}
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {
	clipRotation = (x - clipCenter.x) * 0.5f;
}
