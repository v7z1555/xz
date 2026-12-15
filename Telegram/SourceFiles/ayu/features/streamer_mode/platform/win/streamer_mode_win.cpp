// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026

#include "ayu/features/streamer_mode/platform/win/streamer_mode_win.h"

#include "base/debug_log.h"

#include <QtWidgets/QWidget>

#include <windows.h>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif // WDA_EXCLUDEFROMCAPTURE

namespace AyuFeatures::StreamerMode::Platform {

void SetWindowCaptureExcluded(
		not_null<QWidget*> widget,
		bool excluded) {
	if (!excluded
		&& !widget->testAttribute(Qt::WA_WState_Created)
		&& !widget->windowHandle()) {
		return;
	}
	auto handle = reinterpret_cast<HWND>(widget->winId());
	if (!handle || !IsWindow(handle)) {
		return;
	}
	if (const auto root = GetAncestor(handle, GA_ROOT)) {
		handle = root;
	}
	const auto targetAffinity = excluded
		? DWORD(WDA_EXCLUDEFROMCAPTURE)
		: DWORD(WDA_NONE);
	if (SetWindowDisplayAffinity(handle, targetAffinity)) {
		return;
	}
	const auto err = GetLastError();
	if (excluded && SetWindowDisplayAffinity(handle, WDA_MONITOR)) {
		LOG(("StreamerMode: WDA_EXCLUDEFROMCAPTURE failed (%1), fell back to WDA_MONITOR")
			.arg(err));
	} else {
		LOG(("StreamerMode: SetWindowDisplayAffinity failed (%1)").arg(err));
	}
}

} // namespace AyuFeatures::StreamerMode::Platform
