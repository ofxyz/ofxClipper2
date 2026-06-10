#include "ofxClipper2.h"

namespace ofxClipper2 {

PathD toPathD(const ofPolyline& polyline) {
	PathD path;
	path.reserve(polyline.size());
	for (const auto& v : polyline.getVertices()) {
		path.emplace_back(v.x, v.y);
	}
	return path;
}

PathsD toPathsD(const std::vector<ofPolyline>& polylines) {
	PathsD paths;
	paths.reserve(polylines.size());
	for (const auto& polyline : polylines) {
		paths.push_back(toPathD(polyline));
	}
	return paths;
}

ofPolyline toOfPolyline(const PathD& path, bool close) {
	ofPolyline polyline;
	for (const auto& pt : path) {
		polyline.addVertex(pt.x, pt.y);
	}
	if (close && !path.empty()) {
		polyline.close();
	}
	return polyline;
}

std::vector<ofPolyline> toOfPolylines(const PathsD& paths, bool close) {
	std::vector<ofPolyline> polylines;
	polylines.reserve(paths.size());
	for (const auto& path : paths) {
		polylines.push_back(toOfPolyline(path, close));
	}
	return polylines;
}

void drawPathD(const PathD& path, bool close) {
	if (path.empty()) return;
	ofPolyline polyline = toOfPolyline(path, close);
	polyline.draw();
}

void drawPathsD(const PathsD& paths, bool close) {
	for (const auto& path : paths) {
		drawPathD(path, close);
	}
}

static ClipType toClipType(ClipBooleanOp op) {
	switch (op) {
		case ClipBooleanOp::Intersection: return ClipType::Intersection;
		case ClipBooleanOp::Union: return ClipType::Union;
		case ClipBooleanOp::Difference: return ClipType::Difference;
		case ClipBooleanOp::Xor: return ClipType::Xor;
	}
	return ClipType::Intersection;
}

PathsD booleanOp(ClipBooleanOp op,
				 const PathsD& subjects,
				 const PathsD& clips,
				 FillRule fillRule,
				 int decimalPrecision) {
	return Clipper2Lib::BooleanOp(toClipType(op), fillRule, subjects, clips, decimalPrecision);
}

PathsD booleanOp(ClipBooleanOp op,
				 const std::vector<ofPolyline>& subjects,
				 const std::vector<ofPolyline>& clips,
				 FillRule fillRule,
				 int decimalPrecision) {
	return booleanOp(op, toPathsD(subjects), toPathsD(clips), fillRule, decimalPrecision);
}

} // namespace ofxClipper2
