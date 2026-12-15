// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026

#include "ayu/features/streamer_mode/streamer_mode.h"

#include "ayu/ayu_settings.h"
#include "ayu/features/streamer_mode/platform/platform_streamer_mode.h"
#include "core/application.h"
#include "window/window_controller.h"

#include <QtCore/QEvent>
#include <QtCore/QPointer>
#include <QtCore/QVariant>
#include <QtGui/QPlatformSurfaceEvent>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

namespace AyuFeatures::StreamerMode {

namespace {

constexpr auto kHiddenProperty = "AyuStreamerModeHidden";

[[nodiscard]] bool IsWindowCaptureExcluded(not_null<QWidget*> widget) {
	return widget->property(kHiddenProperty).toBool();
}

void SetWindowCaptureExcluded(QWidget *widget, bool excluded) {
	if (!widget) {
		return;
	}
	const auto window = widget->window();
	if (!window) {
		return;
	}
	Platform::SetWindowCaptureExcluded(window, excluded);
	window->setProperty(kHiddenProperty, excluded);
}

class StreamerModeEventFilter final : public QObject {
public:
	explicit StreamerModeEventFilter(QObject *parent) : QObject(parent) {
	}

protected:
	bool eventFilter(QObject *watched, QEvent *event) override {
		if (!AyuSettings::getInstance().streamerMode()) {
			return QObject::eventFilter(watched, event);
		}
		const auto type = event->type();
		if (type != QEvent::Show
			&& type != QEvent::WinIdChange
			&& type != QEvent::WindowActivate
			&& type != QEvent::PlatformSurface) {
			return QObject::eventFilter(watched, event);
		}
		if (type == QEvent::PlatformSurface) {
			const auto surfaceEvent = static_cast<QPlatformSurfaceEvent*>(event);
			if (surfaceEvent->surfaceEventType()
					!= QPlatformSurfaceEvent::SurfaceCreated) {
				return QObject::eventFilter(watched, event);
			}
		}
		const auto widget = qobject_cast<QWidget*>(watched);
		if (!widget || !widget->isWindow()) {
			return QObject::eventFilter(watched, event);
		}
		SetWindowCaptureExcluded(widget, true);
		if (type == QEvent::Show || type == QEvent::WinIdChange) {
			const auto weak = QPointer<QWidget>(widget);
			crl::on_main(widget, [=] {
				if (weak && AyuSettings::getInstance().streamerMode()) {
					SetWindowCaptureExcluded(weak.data(), true);
				}
			});
		}
		return QObject::eventFilter(watched, event);
	}
};

void EnsureEventFilterInstalled() {
	static auto installed = false;
	if (installed || !qApp) {
		return;
	}
	installed = true;
	qApp->installEventFilter(new StreamerModeEventFilter(qApp));
}

} // namespace

void init() {
	EnsureEventFilterInstalled();
	if (AyuSettings::getInstance().streamerMode()) {
		apply(true);
	}
}

void apply(bool enabled) {
	EnsureEventFilterInstalled();
	Core::App().enumerateWindows([=](not_null<Window::Controller*> window) {
		SetWindowCaptureExcluded(window->widget(), enabled);
	});
	for (const auto widget : QApplication::topLevelWidgets()) {
		if (!widget->windowHandle() && !widget->testAttribute(Qt::WA_WState_Created)) {
			continue;
		}
		if (enabled) {
			if (!widget->isHidden()) {
				SetWindowCaptureExcluded(widget, true);
			}
		} else if (IsWindowCaptureExcluded(widget)) {
			SetWindowCaptureExcluded(widget, false);
		}
	}
}

void hideWidgetWindow(QWidget *widget) {
	EnsureEventFilterInstalled();
	SetWindowCaptureExcluded(widget, true);
}

void showWidgetWindow(QWidget *widget) {
	SetWindowCaptureExcluded(widget, false);
}

} // namespace AyuFeatures::StreamerMode
