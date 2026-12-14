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
#include <iostream>

static void loop(jaw::properties *props) {
	if (input::numGamepads() == 0) return;

	jaw::key k = input::getKey(key::A);
	jaw::key g = input::getGamepad(0)->sony.x;

	if (k.isUp) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(0, 0, 100, 100),
			.color = jaw::color::RED
		}, 0);
		std::cout << "key up\n";
	}
	if (k.isDown) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(100, 0, 200, 100),
			.color = jaw::color::GREEN
		}, 0);
		std::cout << "key down\n";
	}
	if (k.isHeld) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(200, 0, 300, 100),
			.color = jaw::color::BLUE
		}, 0);
	}

	if (g.isUp) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(0, 100, 100, 200),
			.color = jaw::color::RED
		}, 0);
		std::cout << "x btn up\n";
	}
	if (g.isDown) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(100, 100, 200, 200),
			.color = jaw::color::GREEN
		}, 0);
		std::cout << "x btn down\n";
	}
	if (g.isHeld) {
		draw::enqueue(draw::rect{
			.rect = jaw::recti(200, 100, 300, 200),
			.color = jaw::color::BLUE
		}, 0);
	}
}

int main() {
	jaw::properties p;
	engine::start(&p, { .loop = loop });
}
