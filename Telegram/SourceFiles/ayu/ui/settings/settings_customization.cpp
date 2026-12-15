// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/ui/settings/settings_customization.h"

#include "ayu/ayu_settings.h"
#include "ayu/ui/settings/ayu_builder.h"
#include "ayu/ui/settings/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace Settings {

using namespace Builder;
using namespace AyuBuilder;

namespace {

[[nodiscard]] rpl::producer<QString> CustomizationTitle() {
	return rpl::single(u"Customization (Beta)"_q);
}

void BuildNitroSection(SectionBuilder &builder, AyuSectionBuilder &ayu) {
	auto &settings = AyuSettings::getInstance();

	builder.addSubsectionTitle(rpl::single(u"Discord Nitro / RGB Background"_q));

	if (const auto btn = ayu.addSettingToggle({
		.id = u"ayu/nitroThemeEnabled"_q,
		.title = rpl::single(u"RGB & Gradient Background"_q),
		.getter = &AyuSettings::nitroThemeEnabled,
		.setter = &AyuSettings::setNitroThemeEnabled,
		.icon = { &st::menuIconPalette },
	})) {
		ayu.addBetaBadge(btn);
	}

	ayu.addChooseButton({
		.id = u"ayu/nitroThemePreset"_q,
		.title = rpl::single(u"Gradient Preset"_q),
		.boxTitle = rpl::single(u"Gradient Preset"_q),
		.initialSelection = settings.nitroThemePreset(),
		.options = {
			u"Nitro Sunset"_q,
			u"Aurora RGB"_q,
			u"Cyberpunk Neon"_q,
			u"Midnight Velvet"_q,
			u"Ocean Breeze"_q,
			u"Full RGB Spectrum"_q,
		},
		.setter = [](int index) {
			AyuSettings::getInstance().setNitroThemePreset(index);
		},
	});

	ayu.addSettingToggle({
		.id = u"ayu/nitroRgbAnimated"_q,
		.title = rpl::single(u"Animate RGB Flow"_q),
		.getter = &AyuSettings::nitroRgbAnimated,
		.setter = &AyuSettings::setNitroRgbAnimated,
	});

	ayu.addSlider({
		.id = u"ayu/nitroRgbSpeed"_q,
		.title = rpl::single(u"Animation Speed"_q),
		.steps = 9,
		.current = settings.nitroRgbSpeed() - 1,
		.indexToValue = [](int index) { return index + 1; },
		.onChanged = [](int value) {
			AyuSettings::getInstance().setNitroRgbSpeed(value);
		},
		.formatLabel = [](int value) {
			return u"%1x"_q.arg(value);
		},
	});

	ayu.addSlider({
		.id = u"ayu/nitroOpacity"_q,
		.title = rpl::single(u"Gradient Intensity"_q),
		.steps = 18,
		.current = (settings.nitroOpacity() - 10) / 5,
		.indexToValue = [](int index) { return 10 + index * 5; },
		.onChanged = [](int value) {
			AyuSettings::getInstance().setNitroOpacity(value);
		},
		.formatLabel = [](int value) {
			return u"%1%"_q.arg(value);
		},
	});
}

void BuildLiquidGlassSection(SectionBuilder &builder, AyuSectionBuilder &ayu) {
	auto &settings = AyuSettings::getInstance();

	ayu.addSectionDivider();
	builder.addSubsectionTitle(rpl::single(u"Liquid Glass Stylization"_q));

	if (const auto btn = ayu.addSettingToggle({
		.id = u"ayu/liquidGlassEnabled"_q,
		.title = rpl::single(u"Liquid Glass Effect"_q),
		.getter = &AyuSettings::liquidGlassEnabled,
		.setter = &AyuSettings::setLiquidGlassEnabled,
	})) {
		ayu.addBetaBadge(btn);
	}

	ayu.addChooseButton({
		.id = u"ayu/liquidGlassStyle"_q,
		.title = rpl::single(u"Glass Material (Windows)"_q),
		.boxTitle = rpl::single(u"Glass Material"_q),
		.initialSelection = settings.liquidGlassStyle(),
		.options = {
			u"Acrylic (Frosted)"_q,
			u"Mica (Smooth)"_q,
			u"Tabbed Glass"_q,
		},
		.setter = [](int index) {
			AyuSettings::getInstance().setLiquidGlassStyle(index);
		},
	});

	ayu.addSlider({
		.id = u"ayu/liquidGlassOpacity"_q,
		.title = rpl::single(u"Glass Surface Sheen"_q),
		.steps = 14,
		.current = (settings.liquidGlassOpacity() - 25) / 5,
		.indexToValue = [](int index) { return 25 + index * 5; },
		.onChanged = [](int value) {
			AyuSettings::getInstance().setLiquidGlassOpacity(value);
		},
		.formatLabel = [](int value) {
			return u"%1%"_q.arg(value);
		},
	});

	builder.addSkip();
}

const auto kMeta = BuildHelper({
	.id = AyuCustomization::Id(),
	.parentId = AyuMain::Id(),
	.title = &CustomizationTitle,
	.icon = &st::menuIconPalette,
}, [](SectionBuilder &builder) {
	auto ayu = AyuSectionBuilder(builder);

	builder.addSkip();
	BuildNitroSection(builder, ayu);
	BuildLiquidGlassSection(builder, ayu);
});

} // namespace

rpl::producer<QString> AyuCustomization::title() {
	return CustomizationTitle();
}

AyuCustomization::AyuCustomization(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void AyuCustomization::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type AyuCustomizationId() {
	return AyuCustomization::Id();
}

} // namespace Settings
