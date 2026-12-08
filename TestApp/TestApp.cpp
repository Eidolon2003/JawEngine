/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2025-2026 Julian Williams
 *
 * JawEngine 0.2.2
 * https://github.com/Eidolon2003/JawEngine
 */

// Sprite demo

#include <JawEngine.h>
#include <libs/sprite.h>

static void init(jaw::properties *props) {
	jaw::vec2i bmpSize;
	jaw::argb *pixels = asset::bmp("F:\\assets\\test-animation\\source\\Aim.png", &bmpSize);
	jaw::bmpid bmp = draw::createBmp(bmpSize);
	draw::writeBmp(bmp, pixels, bmpSize);
	(void)sprite::create({
		.frameSize = bmpSize,
		.fullSize = bmpSize,
		.bmp = bmp,
		.mirrorX = true,
		.mirrorY = true
	});
}

int main() {
	jaw::properties p;
	engine::start(&p, { .init = init });
}

#include <libs/sprite.cpp>