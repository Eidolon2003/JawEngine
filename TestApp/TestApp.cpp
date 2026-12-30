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
#include <iostream>

static void init(jaw::properties *props) {
	// intentionally unalign the head
	util::frameAllocator->head = (void*)((uintptr_t)util::frameAllocator->head | 1);
	std::cout << "unaligned: " << util::frameAllocator->head << '\n';

	// use the align funtion to align to 16 bytes
	util::frameAllocator->align(16);
	std::cout << "aligned to 16: " << util::frameAllocator->head << '\n';

	// unalign it again
	util::frameAllocator->head = (void*)((uintptr_t)util::frameAllocator->head + 1);
	std::cout << "+1: " << util::frameAllocator->head << '\n';

	// allocate an aligned integer
	int *p = util::frameAllocator->alloc<int>(1);
	std::cout << "aligned integer: " << p << '\n';
	std::cout << "new head       : " << util::frameAllocator->head << '\n';

	engine::stop();
}

int main(int argc, char **argv) {
	jaw::properties p {};
	engine::start(&p, { .init = init });
}
