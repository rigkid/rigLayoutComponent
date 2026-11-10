#include "rigLayoutComponent.h"

#include "CLayout.h"
#include "LayoutSerializers.h"
#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "rigProject.h"

#include <memory>
#include <spdlog/spdlog.h>

namespace rigkit {

rigLayoutComponent::rigLayoutComponent() : IPack("rigLayoutComponent") {}

bool rigLayoutComponent::init() {
	spdlog::info("[rigLayoutComponent] init");
	return true;
}

void rigLayoutComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}
	ecs->registerComponent<ecs::CLayoutMaster>("LayoutMaster", true);
	ecs->registerComponent<ecs::CLayoutAppliedMaster>("LayoutAppliedMaster", true);
	ecs->registerComponent<ecs::CLayoutFacing>("LayoutFacing", true);
	ecs->registerComponent<ecs::CDocumentLayer>("DocumentLayer", true);
	ecs->registerComponent<ecs::CLayerRef>("LayerRef", true);
	ecs->registerComponent<ecs::CLayoutGrid>("LayoutGrid", true);
	ecs->registerComponent<ecs::CLayoutSection>("LayoutSection", true);
	ecs->registerComponent<ecs::CTextFrame>("TextFrame", true);
	ecs->registerComponent<ecs::CLayoutParagraphStyle>("LayoutParagraphStyle", true);
	ecs->registerComponent<ecs::CLayoutCharacterStyle>("LayoutCharacterStyle", true);
	ecs->registerComponent<ecs::CLayoutFrameChain>("LayoutFrameChain", true);
	ecs->registerComponent<ecs::CLayoutTableStyle>("LayoutTableStyle", true);
	ecs->registerComponent<ecs::CLayoutObjectStyle>("LayoutObjectStyle", true);
	ecs->registerComponent<ecs::CLayoutAppliedObjectStyle>("LayoutAppliedObjectStyle", true);
	ecs->registerComponent<ecs::CLink>("Link", true);

	if (auto* doc = getPack<rigProject>("rigProject")) {
		layout::registerSerializers(doc->serializer().registry());
	}
	spdlog::info("[rigLayoutComponent] registered layout PODs + codecs");
}

} // namespace rigkit

namespace {
struct rigLayoutComponentRegistrar {
	rigLayoutComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigLayoutComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigLayoutComponent>());
		});
	}
};
static rigLayoutComponentRegistrar rigLayoutComponent_auto_reg;
} // namespace
