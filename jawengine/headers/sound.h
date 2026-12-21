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

#pragma once

#include "types.h"

namespace sound {
	constexpr size_t MAX_NUM_SOUNDS = 256;

	// Create a new empty sound buffer
	jaw::soundid create();

	// Write a stream of samples into a sound buffer, and whether it should loop
	// The sound system retains a pointer to the sample data you give it, it is not copied internally
	// This means the data must either come from the asset system (engine lifetime),
	// or otherwise have a long lifetime
	bool write(jaw::soundid id, int16_t *sampleData, size_t numSamples, bool loop);

	// Start playing a sound from the beginning
	void start(jaw::soundid);

	// Stop playing a sound
	void stop(jaw::soundid);

	// Stop playing all sounds
	void stopAll();

	// Set the master volume
	// Volume defaults to 1.0 (no gain) at startup
	void masterVolume(float);

	// Set the volume on a particular sound
	// Volume defaults to 1.0 (no gain)
	void soundVolume(jaw::soundid, float);

	// A sound is considered empty when:
	//	1. It's been created but not yet written to
	//	2. A non-looping sound has finished playing
	//  3. A bad ID is passed
	bool empty(jaw::soundid);
}