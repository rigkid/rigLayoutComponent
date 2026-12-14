#pragma once

#include <glm/glm.hpp>
#include <cstdint>
#include <entt/entt.hpp>
#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Master page marker - data only. Speaks `rig.layout.master`.
 * @details Interior: left / right / single. Cover panels: back / spine / front /
 * flap / bind (matched by panel role when applying to a cover spread).
 */
struct CLayoutMaster {
	/// 0 left, 1 right, 2 single, 3 back, 4 spine, 5 front, 6 flap, 7 bind
	int side = 2;

	std::vector<sProp> GetProperties() {
		static const char* const kSide[] = {"Left",	 "Right", "Single", "Back",
											"Spine", "Front", "Flap",	"Bind"};
		return {{0, "Side", EPT_ENUM, &side, kSide, 8}};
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
 * @details @c allPagesSpread groups every document page into one N-leaf spread
 * (cover wraps). Default pairing follows @c startSide (recto = first page alone,
 * then pairs; verso = pairs from the first page). Locked longer runs use
 * `CPage::keepWithNext`.
 */
struct CLayoutFacing {
	bool enabled = true;
	int binding = 0; ///< 0 = left, 1 = right
	/// When true with facing on, all document pages form one spread (gatefold / cover).
	bool allPagesSpread = false;
	/// 1 = recto (default), 2 = verso. 0 treated as recto.
	int startSide = 1;

	std::vector<sProp> GetProperties() {
		static const char* const kBind[] = {"Left", "Right"};
		static const char* const kSide[] = {"Recto", "Recto", "Verso"};
		return {{0, "Enabled", EPT_BOOL, &enabled},
				{1, "Binding", EPT_ENUM, &binding, kBind, 2},
				{2, "All Pages Spread", EPT_BOOL, &allPagesSpread},
				{3, "Start On", EPT_ENUM, &startSide, kSide, 3}};
	}
};

/**
 * @brief Document-wide master chrome preferences - data only. Speaks `rig.layout.chrome`.
 * @details Compose on the project entity. Page size and margins stay on `CPage`; facing stays on
 * `CLayoutFacing`. Hosts stamp running head, folio, and trim outline onto masters from these.
 */
struct CLayoutChrome {
	bool runningHead = false;
	std::string runningHeader;
	bool pageNumbers = true;
	bool pageOutline = true;

	std::vector<sProp> GetProperties() {
		return {{0, "Running Head", EPT_BOOL, &runningHead},
				{1, "Running Header", EPT_STRING, &runningHeader},
				{2, "Page Numbers", EPT_BOOL, &pageNumbers},
				{3, "Page Outline", EPT_BOOL, &pageOutline}};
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
 * @details Columns and gutters define a modular column grid. Optional @c rows /
 * @c rowGutter add a modular row grid (1 = column-only, backwards-compatible).
 * Lengths are points; hosts convert to the page unit at the edge.
 */
struct CLayoutGrid {
	bool baselineEnabled = true;
	float baselineStart = 0.f;
	float baselineIncrement = 13.f;
	float baselineViewThreshold = 0.5f;
	int columns = 1;
	float gutter = 12.f;
	int rows = 1;			 ///< 1 = column-only grid
	float rowGutter = 12.f; ///< points, matching @c gutter

	std::vector<sProp> GetProperties() {
		return {{0, "Baseline", EPT_BOOL, &baselineEnabled},
				{1, "Baseline Start", EPT_FLOAT, &baselineStart},
				{2, "Baseline Increment", EPT_FLOAT, &baselineIncrement},
				{3, "View Threshold", EPT_FLOAT, &baselineViewThreshold},
				{4, "Columns", EPT_INT, &columns},
				{5, "Gutter", EPT_FLOAT, &gutter},
				{6, "Rows", EPT_INT, &rows},
				{7, "Row Gutter", EPT_FLOAT, &rowGutter}};
	}
};

/**
 * @brief One declarative layout rule. See `CLayoutConditions`.
 * @details Kind and target are packed enums (kebab-case on the wire).
 */
struct SLayoutCondition {
	/// 0 left-to-left, 1 right-to-right, 2 top-to-top, 3 bottom-to-bottom,
	/// 4 center-x, 5 center-y, 6 fit-width, 7 fit-height, 8 fit-box,
	/// 9 fit-grid-cell, 10 shrink-to-text-height, 11 float-top, 12 float-left,
	/// 13 below-ref, 14 right-of-ref, 15 snap-top-to-baseline
	int kind = 0;
	/// 0 margin, 1 trim, 2 bleed, 3 grid-cell, 4 sibling
	int target = 0;
	entt::entity ref{entt::null};
	int col = 0;
	int row = 0;
	int colSpan = 1;
	int rowSpan = 1;
	float offset = 0.f;
	float minValue = 0.f;
};

/**
 * @brief Declarative layout rules on a page item. Speaks `rig.layout.conditions`.
 * @details Solved on demand or during compose - never every frame. Toggle
 * @c enabled to freeze a hand-adjusted pose across later solves.
 */
struct CLayoutConditions {
	bool enabled = true;
	float padTop = 0.f;
	float padRight = 0.f;
	float padBottom = 0.f;
	float padLeft = 0.f;
	std::vector<SLayoutCondition> rules;

	std::vector<sProp> GetProperties() {
		return {{0, "Enabled", EPT_BOOL, &enabled},
				{1, "Pad Top", EPT_FLOAT, &padTop},
				{2, "Pad Right", EPT_FLOAT, &padRight},
				{3, "Pad Bottom", EPT_FLOAT, &padBottom},
				{4, "Pad Left", EPT_FLOAT, &padLeft}};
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
 * @brief One tab stop on a paragraph style. Position is page units.
 * @details Alignment: 0 left, 1 center, 2 right, 3 decimal (`alignOn`).
 */
struct STabStop {
	float position = 0.f;
	int alignment = 0;
	std::string alignOn = ".";
	std::string leader;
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
	/// Hanging punctuation. Fulfillment (story flow leaves this to the host).
	bool opticalMargin = false;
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
	std::vector<STabStop> tabStops;
	std::string importedId; ///< Importer identity (IDML Self). `name` stays the panel label.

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
				{19, "Hyphenate", EPT_BOOL, &hyphenate},
				{20, "Optical Margin", EPT_BOOL, &opticalMargin},
				{21, "Letter Space Min", EPT_FLOAT, &letterSpacingMin},
				{22, "Letter Space Max", EPT_FLOAT, &letterSpacingMax}};
	}
};

/**
 * @brief Local paragraph formatting that differs from the applied style.
 * @details Lives on the same entity as `CStoryParagraph`. `mask` names which
 * fields replace the resolved style at compose time. Fulfillment: the story
 * still only stores which style it uses.
 */
struct CParagraphOverride {
	static constexpr bool kNoProperties = true;
	static constexpr uint32_t Font = 1u << 0;
	static constexpr uint32_t FontSize = 1u << 1;
	static constexpr uint32_t Leading = 1u << 2;
	static constexpr uint32_t Alignment = 1u << 3;
	static constexpr uint32_t SpaceBefore = 1u << 4;
	static constexpr uint32_t SpaceAfter = 1u << 5;
	static constexpr uint32_t FirstIndent = 1u << 6;
	static constexpr uint32_t LeftIndent = 1u << 7;
	static constexpr uint32_t RightIndent = 1u << 8;
	static constexpr uint32_t Tracking = 1u << 9;
	static constexpr uint32_t WordSpacing = 1u << 10;
	static constexpr uint32_t LetterSpacing = 1u << 11;
	static constexpr uint32_t OpticalMargin = 1u << 12;
	static constexpr uint32_t LastLine = 1u << 13;
	static constexpr uint32_t BaselineGrid = 1u << 14;
	static constexpr uint32_t Color = 1u << 15;
	static constexpr uint32_t Tabs = 1u << 16;

	uint32_t mask = 0;
	entt::entity font{entt::null};
	float fontSize = 10.f;
	float leading = 13.f;
	int alignment = 0;
	float spaceBefore = 0.f;
	float spaceAfter = 0.f;
	float firstLineIndent = 0.f;
	float leftIndent = 0.f;
	float rightIndent = 0.f;
	float tracking = 0.f;
	float wordSpacingMin = 80.f;
	float wordSpacingDesired = 100.f;
	float wordSpacingMax = 133.f;
	float letterSpacingMin = 0.f;
	float letterSpacingMax = 0.f;
	bool opticalMargin = false;
	int lastLineAlignment = 0;
	bool alignToBaselineGrid = false;
	bool baselineGridFirstLineOnly = false;
	glm::vec4 rgba{0.f, 0.f, 0.f, 1.f};
	std::vector<STabStop> tabStops;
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
	bool underline = false;
	bool strikeThrough = false;
	std::string importedId; ///< Importer identity (IDML Self). `name` stays the panel label.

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
				{8, "Color", EPT_COLOR, &rgba.x},
				{9, "Underline", EPT_BOOL, &underline},
				{10, "Strikethrough", EPT_BOOL, &strikeThrough}};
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
	/// Authored frames only: text that outruns the last frame stays overset and the
	/// host adds no pages (a fixed layout such as an IDML cover). Default off.
	bool fixed = false;

	std::vector<sProp> GetProperties() {
		return {{0, "Overset", EPT_BOOL, &overset}, {1, "Fixed", EPT_BOOL, &fixed}};
	}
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
	float cellSize = 8.75f;				///< Cell type size (pt)
	float cellLeading = 13.f;			///< Cell line height (pt)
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

/**
 * @brief Named frame appearance the PDF writer can emit. Speaks `rig.layout.object_style`.
 * @details Fill and stroke are RGB. Stroke weight, dash, cap, and join are points.
 * Overprint maps to PDF ExtGState `op` / `OP`. Opacity, corner radius, shadows,
 * glows, feathers, and blend modes are absent: the PDF writer does not emit them.
 */
struct CLayoutObjectStyle {
	std::string name;
	bool fillOn = false;
	float fillR = 1.f;
	float fillG = 1.f;
	float fillB = 1.f;
	bool fillOverprint = false;
	bool strokeOn = true;
	float strokeR = 0.f;
	float strokeG = 0.f;
	float strokeB = 0.f;
	bool strokeOverprint = false;
	float strokePt = 1.f;
	int strokeCap = 0;	///< 0 butt, 1 square, 2 round
	int strokeJoin = 0; ///< 0 miter, 1 bevel, 2 round
	float dashPt = 0.f; ///< 0 = solid
	float gapPt = 0.f;
	float dashOffsetPt = 0.f;

	std::vector<sProp> GetProperties() {
		static const char* const kCap[] = {"Butt", "Square", "Round"};
		static const char* const kJoin[] = {"Miter", "Bevel", "Round"};
		return {{0, "Name", EPT_STRING, &name},
				{1, "Fill", EPT_BOOL, &fillOn},
				{2, "Fill R", EPT_FLOAT, &fillR},
				{3, "Fill G", EPT_FLOAT, &fillG},
				{4, "Fill B", EPT_FLOAT, &fillB},
				{5, "Fill Overprint", EPT_BOOL, &fillOverprint},
				{6, "Stroke", EPT_BOOL, &strokeOn},
				{7, "Stroke R", EPT_FLOAT, &strokeR},
				{8, "Stroke G", EPT_FLOAT, &strokeG},
				{9, "Stroke B", EPT_FLOAT, &strokeB},
				{10, "Stroke Overprint", EPT_BOOL, &strokeOverprint},
				{11, "Stroke pt", EPT_FLOAT, &strokePt},
				{12, "Cap", EPT_ENUM, &strokeCap, kCap, 3},
				{13, "Join", EPT_ENUM, &strokeJoin, kJoin, 3},
				{14, "Dash pt", EPT_FLOAT, &dashPt},
				{15, "Gap pt", EPT_FLOAT, &gapPt},
				{16, "Dash Offset pt", EPT_FLOAT, &dashOffsetPt}};
	}
};

/**
 * @brief Object style on a frame, path, ellipse, or line. Speaks `rig.layout.applied_object_style`.
 * @details `fillPaint` / `strokePaint` are bake caches (CColor) used when overprint is on.
 */
struct CLayoutAppliedObjectStyle {
	entt::entity style{entt::null};
	entt::entity fillPaint{entt::null};
	entt::entity strokePaint{entt::null};

	std::vector<sProp> GetProperties() { return {}; }
};

/**
 * @brief Declared file for a placed graphic. Speaks `rig.layout.link`.
 * @details `uri` is what the document named (often a `file:` path from another
 * machine). `expected` is where Relay looks (`Links/` beside the IDML).
 * `CAssetRef.path` is the file we actually opened, or `expected` when missing.
 */
struct CLink {
	std::string name;
	std::string uri;
	std::string expected;

	std::vector<sProp> GetProperties() {
		return {{0, "Name", EPT_STRING, &name},
				{1, "URI", EPT_STRING, &uri},
				{2, "Expected", EPT_STRING, &expected}};
	}
};

} // namespace ecs
} // namespace rigkit
