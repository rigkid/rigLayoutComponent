#pragma once

#include <glm/glm.hpp>
#include <entt/entt.hpp>
#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Master page marker - data only. Speaks `rig.layout.master`.
 */
struct CLayoutMaster {
	int side = 2; ///< 0 = left, 1 = right, 2 = single

	std::vector<sProp> GetProperties() {
		static const char* const kSide[] = {"Left", "Right", "Single"};
		return {{0, "Side", EPT_ENUM, &side, kSide, 3}};
	}
};

/**
 * @brief Applied master on a document page - data only. Speaks `rig.layout.applied_master`.
 */
struct CLayoutAppliedMaster {
	entt::entity master{entt::null};

	std::vector<sProp> GetProperties() { return {}; }
};

/**
 * @brief Facing-pages preference - data only. Speaks `rig.layout.facing`.
 */
struct CLayoutFacing {
	bool enabled = true;
	int binding = 0; ///< 0 = left, 1 = right

	std::vector<sProp> GetProperties() {
		static const char* const kBind[] = {"Left", "Right"};
		return {{0, "Enabled", EPT_BOOL, &enabled}, {1, "Binding", EPT_ENUM, &binding, kBind, 2}};
	}
};

/**
 * @brief Named document layer - data only. Speaks `rig.layout.layer`.
 * @details InDesign-style: one stack for the whole document. Page items
 * point here via `CLayerRef`. Per-item `CLayer` remains the z-order /
 * visibility chrome inside a layer.
 */
struct CDocumentLayer {
	std::string name = "Layer 1";
	bool visible = true;
	bool locked = false;
	int order = 0;
	float colorR = 0.35f;
	float colorG = 0.55f;
	float colorB = 0.85f;
	float colorA = 1.0f;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name},		{1, "Visible", EPT_BOOL, &visible},
				{2, "Locked", EPT_BOOL, &locked},	{3, "Order", EPT_INT, &order},
				{4, "Color R", EPT_FLOAT, &colorR}, {5, "Color G", EPT_FLOAT, &colorG},
				{6, "Color B", EPT_FLOAT, &colorB}, {7, "Color A", EPT_FLOAT, &colorA}};
	}
};

/**
 * @brief Membership of a page item in a document layer. Speaks `rig.layout.layer_ref`.
 */
struct CLayerRef {
	entt::entity layer{entt::null};

	std::vector<sProp> GetProperties() { return {}; }
};

/**
 * @brief Document (or master) grid - data only. Speaks `rig.layout.grid`.
 */
struct CLayoutGrid {
	bool baselineEnabled = true;
	float baselineStart = 0.f;
	float baselineIncrement = 13.f;
	float baselineViewThreshold = 0.5f;
	int columns = 1;
	float gutter = 12.f;

	std::vector<sProp> GetProperties() {
		return {{0, "Baseline", EPT_BOOL, &baselineEnabled},
				{1, "Baseline Start", EPT_FLOAT, &baselineStart},
				{2, "Baseline Increment", EPT_FLOAT, &baselineIncrement},
				{3, "View Threshold", EPT_FLOAT, &baselineViewThreshold},
				{4, "Columns", EPT_INT, &columns},
				{5, "Gutter", EPT_FLOAT, &gutter}};
	}
};

/**
 * @brief Section start on a document page. Speaks `rig.layout.section`.
 */
struct CLayoutSection {
	std::string name;
	int numberingStyle = 0; ///< 0 arabic, 1 roman, 2 Roman, 3 alpha, 4 Alpha
	int startAt = 1;
	std::string prefix;
	int startSide = 0; ///< 0 any, 1 recto (right), 2 verso (left)

	std::vector<sProp> GetProperties() {
		static const char* const kStyle[] = {"1, 2, 3", "i, ii, iii", "I, II, III", "a, b, c",
											 "A, B, C"};
		static const char* const kSide[] = {"Any", "Recto", "Verso"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "Numbering", EPT_ENUM, &numberingStyle, kStyle, 5},
				{2, "Start At", EPT_INT, &startAt},
				{3, "Prefix", EPT_STRING, &prefix},
				{4, "Start On", EPT_ENUM, &startSide, kSide, 3}};
	}
};

/**
 * @brief Text-frame options on a `CRectangle`. Speaks `rig.layout.text_frame`.
 */
struct CTextFrame {
	float insetTop = 0.f;
	float insetRight = 0.f;
	float insetBottom = 0.f;
	float insetLeft = 0.f;
	int columns = 1;
	float gutter = 12.f;
	int verticalAlign = 0; ///< 0 top, 1 center, 2 bottom
	bool overset = false;

	std::vector<sProp> GetProperties() {
		static const char* const kVAlign[] = {"Top", "Center", "Bottom"};
		return {{0, "Inset Top", EPT_FLOAT, &insetTop},
				{1, "Inset Right", EPT_FLOAT, &insetRight},
				{2, "Inset Bottom", EPT_FLOAT, &insetBottom},
				{3, "Inset Left", EPT_FLOAT, &insetLeft},
				{4, "Columns", EPT_INT, &columns},
				{5, "Gutter", EPT_FLOAT, &gutter},
				{6, "Vertical Align", EPT_ENUM, &verticalAlign, kVAlign, 3}};
	}
};

/**
 * @brief GREP style rule: text matching an ECMAScript regex takes a character
 * style. Rules live on the paragraph style and apply in order to text that no
 * authored character style already claims - authored styling always wins.
 */
struct SGrepRule {
	std::string pattern;			///< ECMAScript regex, matched within each run
	entt::entity style{entt::null}; ///< CLayoutCharacterStyle entity to apply
};

/**
 * @brief Visual map for a story paragraph style - data only. Speaks `rig.layout.paragraph_style`.
 */
struct CLayoutParagraphStyle {
	std::string name;
	entt::entity storyStyle{entt::null};
	entt::entity basedOn{entt::null};
	entt::entity font{entt::null};
	float fontSize = 10.f;
	float leading = 13.f;
	int alignment = 0; ///< 0 left, 1 center, 2 right, 3 justify
	float spaceBefore = 0.f;
	float spaceAfter = 6.f;
	float firstLineIndent = 0.f;
	float leftIndent = 0.f;
	float rightIndent = 0.f;
	float tracking = 0.f; ///< thousandths of an em
	float wordSpacingMin = 80.f;
	float wordSpacingDesired = 100.f;
	float wordSpacingMax = 133.f;
	float letterSpacingMin = 0.f;
	float letterSpacingMax = 0.f;
	int lastLineAlignment = 0; ///< 0 left, 1 center, 2 right, 3 justify
	int keepFirstLines = 2;	   ///< min lines left before a frame/page break (orphans; 0 = off)
	int keepLastLines = 2;	   ///< min lines carried past a frame/page break (widows; 0 = off)
	int keepLastWords = 2;	   ///< min words on the paragraph's last line (runts; 0/1 = off)
	bool hyphenate = true;	   ///< dictionary hyphenation (authored soft hyphens always break)
	bool alignToBaselineGrid = false;
	bool baselineGridFirstLineOnly = false;
	entt::entity paint{entt::null};
	glm::vec4 rgba{0.f, 0.f, 0.f, 1.f}; ///< host convenience when paint absent
	std::vector<SGrepRule> grepRules;	///< GREP styles; a style defining any replaces inherited

	std::vector<sProp> GetProperties() {
		static const char* const kAlign[] = {"Left", "Center", "Right", "Justify"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "Font Size", EPT_FLOAT, &fontSize},
				{2, "Leading", EPT_FLOAT, &leading},
				{3, "Align", EPT_ENUM, &alignment, kAlign, 4},
				{4, "Space Before", EPT_FLOAT, &spaceBefore},
				{5, "Space After", EPT_FLOAT, &spaceAfter},
				{6, "First Indent", EPT_FLOAT, &firstLineIndent},
				{7, "Left Indent", EPT_FLOAT, &leftIndent},
				{8, "Right Indent", EPT_FLOAT, &rightIndent},
				{9, "Tracking", EPT_FLOAT, &tracking},
				{10, "Word Space Min", EPT_FLOAT, &wordSpacingMin},
				{11, "Word Space Desired", EPT_FLOAT, &wordSpacingDesired},
				{12, "Word Space Max", EPT_FLOAT, &wordSpacingMax},
				{13, "Align to Baseline", EPT_BOOL, &alignToBaselineGrid},
				{14, "Baseline First Line", EPT_BOOL, &baselineGridFirstLineOnly},
				{15, "Color", EPT_COLOR, &rgba.x},
				{16, "Keep First Lines", EPT_INT, &keepFirstLines},
				{17, "Keep Last Lines", EPT_INT, &keepLastLines},
				{18, "Keep Last Words", EPT_INT, &keepLastWords},
				{19, "Hyphenate", EPT_BOOL, &hyphenate}};
	}
};

/**
 * @brief Visual map for a story character style - data only. Speaks `rig.layout.character_style`.
 */
struct CLayoutCharacterStyle {
	std::string name;
	entt::entity storyStyle{entt::null};
	entt::entity basedOn{entt::null};
	entt::entity font{entt::null};
	float fontSize = 0.f; ///< 0 = inherit
	entt::entity paint{entt::null};
	glm::vec4 rgba{0.f, 0.f, 0.f, 1.f};
	bool italic = false;
	bool bold = false;
	float tracking = 0.f;
	int kerningMode = 1; ///< 0 off, 1 metrics
	float baselineShift = 0.f;
	int caseOption = 0; ///< 0 none, 1 upper, 2 lower, 3 small caps

	std::vector<sProp> GetProperties() {
		static const char* const kKern[] = {"Off", "Metrics"};
		static const char* const kCase[] = {"None", "Uppercase", "Lowercase", "Small Caps"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "Font Size", EPT_FLOAT, &fontSize},
				{2, "Italic", EPT_BOOL, &italic},
				{3, "Bold", EPT_BOOL, &bold},
				{4, "Tracking", EPT_FLOAT, &tracking},
				{5, "Kerning", EPT_ENUM, &kerningMode, kKern, 2},
				{6, "Baseline Shift", EPT_FLOAT, &baselineShift},
				{7, "Case", EPT_ENUM, &caseOption, kCase, 4},
				{8, "Color", EPT_COLOR, &rgba.x}};
	}
};

/**
 * @brief Frame chain for a story - data only. Speaks `rig.layout.frame_chain`.
 */
struct CLayoutFrameChain {
	entt::entity story{entt::null};
	std::vector<entt::entity> frames;
	entt::entity master{entt::null};
	bool overset = false;

	std::vector<sProp> GetProperties() { return {{0, "Overset", EPT_BOOL, &overset}}; }
};

/**
 * @brief Table chrome - data only. Speaks `rig.layout.table_style`.
 */
struct CLayoutTableStyle {
	std::string name;
	float borderStroke = 0.5f;
	entt::entity borderColor{entt::null};	///< Paint entity (CColor) for the outline
	entt::entity headerFill{entt::null};	///< Paint entity for the header row band
	entt::entity rowStripeFill{entt::null}; ///< Paint entity for the body row stripe
	float cellInset = 4.f;
	float cellSize = 8.75f;	  ///< Cell type size (pt)
	float cellLeading = 13.f; ///< Cell line height (pt)
	entt::entity cellInk{entt::null};	///< Paint entity (CColor) for body cell text
	entt::entity headerInk{entt::null}; ///< Paint entity for header row text

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name},
				{1, "Border Stroke", EPT_FLOAT, &borderStroke},
				{2, "Cell Inset", EPT_FLOAT, &cellInset},
				{3, "Cell Size", EPT_FLOAT, &cellSize},
				{4, "Cell Leading", EPT_FLOAT, &cellLeading}};
	}
};

} // namespace ecs
} // namespace rigkit
