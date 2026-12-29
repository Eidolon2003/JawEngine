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

#include <JawEngine.h>

jaw::bmpid premultipliedBmp;
jaw::bmpid straightBmp;

static void init(jaw::properties *props) {
	draw::setBackgroundColor(jaw::color::RED);

	premultipliedBmp = draw::createRenderableBmp(jaw::vec2i(1,1));
	straightBmp = draw::createRenderableBmp(jaw::vec2i(1,1));

	jaw::argb straightPix = 0x770000FF;
	jaw::argb premultipliedPix = 0x77000077;

	draw::writeBmp(straightBmp, &straightPix, 1);
	draw::writeBmpPremultiplied(premultipliedBmp, &premultipliedPix, 1);
}

static void loop(jaw::properties *props) {
	draw::enqueue<draw::bmp>({
		.bmp = straightBmp,
		.src = jaw::recti(0, 0, 1, 1),
		.dest = jaw::recti(0, 0, 1, 1)
	}, 0);

	draw::enqueue<draw::bmp>({
		.bmp = premultipliedBmp,
		.src = jaw::recti(0, 0, 1, 1),
		.dest = jaw::recti(1, 1, 2, 2)
	}, 0);
}

int main(int argc, char **argv) {
	jaw::properties p { .size = { 2, 2 }, .scale = 500 };
	engine::start(&p, { .init = init, .loop = loop });
}
