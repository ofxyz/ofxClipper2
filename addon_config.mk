meta:
	ADDON_NAME = ofxClipper2
	ADDON_DESCRIPTION = OpenFrameworks wrapper for Clipper2 polygon clipping, offsetting and triangulation
	ADDON_AUTHOR = ofKitty
	ADDON_TAGS = "geometry" "polygon" "clipping"
	ADDON_URL = https://github.com/ofxyz/ofxClipper2

common:
	ADDON_INCLUDES = src
	ADDON_INCLUDES += libs/Clipper2/CPP/Clipper2Lib/include

	ADDON_DEFINES = CLIPPER2_MAX_DECIMAL_PRECISION=8

	ADDON_SOURCES_EXCLUDE = libs/Clipper2/CPP/Examples/%
	ADDON_SOURCES_EXCLUDE += libs/Clipper2/CPP/Tests/%
	ADDON_SOURCES_EXCLUDE += libs/Clipper2/CPP/BenchMark/%
	ADDON_SOURCES_EXCLUDE += libs/Clipper2/CPP/Utils/%
	ADDON_SOURCES_EXCLUDE += libs/Clipper2/DLL/%

	ADDON_INCLUDES_EXCLUDE = libs/Clipper2/CPP/Examples/%
	ADDON_INCLUDES_EXCLUDE += libs/Clipper2/CPP/Tests/%
	ADDON_INCLUDES_EXCLUDE += libs/Clipper2/CPP/BenchMark/%
	ADDON_INCLUDES_EXCLUDE += libs/Clipper2/CPP/Utils/%
	ADDON_INCLUDES_EXCLUDE += libs/Clipper2/DLL/%

linux64:
linuxarmv6l:
linuxarmv7l:
osx:
ios:
tvos:
vs:
msys2:
