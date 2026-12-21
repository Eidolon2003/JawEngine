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
#include <cstdio>

static int x;
static jaw::soundid sid;

static void init(jaw::properties *props) {
	size_t fileSize;
	const char *fileData = (const char *)asset::file("D:\\Users\\julia\\Desktop\\music.abc", &fileSize);
	if (!fileData) {
		std::puts("Couldn't find music.abc");
		return;
	}

	size_t numSamples;
	int16_t *sampleData = asset::abc(fileData, &numSamples, {}, x);
	if (!sampleData) {
		std::puts("Failed to parse music.abc");
		return;
	}

	sid = sound::create();
	if (sid == jaw::INVALID_ID || !sound::write(sid, sampleData, numSamples, false)) {
		std::puts("Failed to create sound");
		return;
	}

	sound::start(sid);
}

static void loop(jaw::properties *props) {
	// Exit the program when the sound is finished playing
	if (sound::empty(sid)) engine::stop();
}

int main(int argc, char **argv) {
	if (argc != 2) return 1;
	x = atoi(argv[1]);

	jaw::properties p;
	engine::start(&p, { .init = init, .loop = loop });
}
