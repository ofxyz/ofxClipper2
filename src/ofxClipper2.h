#pragma once

#include "ofMain.h"
#include "clipper2/clipper.h"

namespace ofxClipper2 {

using namespace Clipper2Lib;

// --- of <-> Clipper2 conversion ---

PathD toPathD(const ofPolyline& polyline);
PathsD toPathsD(const std::vector<ofPolyline>& polylines);
ofPolyline toOfPolyline(const PathD& path, bool close = true);
std::vector<ofPolyline> toOfPolylines(const PathsD& paths, bool close = true);

// --- drawing helpers ---

void drawPathD(const PathD& path, bool close = true);
void drawPathsD(const PathsD& paths, bool close = true);

// --- boolean operations (double precision) ---

enum class ClipBooleanOp {
	Intersection,
	Union,
	Difference,
	Xor
};

PathsD booleanOp(ClipBooleanOp op,
				 const PathsD& subjects,
				 const PathsD& clips,
				 FillRule fillRule = FillRule::NonZero,
				 int decimalPrecision = 2);

PathsD booleanOp(ClipBooleanOp op,
				 const std::vector<ofPolyline>& subjects,
				 const std::vector<ofPolyline>& clips,
				 FillRule fillRule = FillRule::NonZero,
				 int decimalPrecision = 2);

} // namespace ofxClipper2
