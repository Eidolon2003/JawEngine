/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Julian Williams
 *
 * JawEngine 0.2.2
 * https://github.com/Eidolon2003/JawEngine
 */

#pragma once

// The slotAllocator is used for dynamically allocating slots in a fixed size pool
// It's used throughout the engine itself as a solution for not passing around raw pointers.
// IDs returned by this allocator can stably refer to the allocated data,
// and idtoptr will safely return a nullptr when the data no longer exists.
template <typename IDT, typename T, size_t MAX_NUM>
struct slotAllocator {
	static_assert(std::is_same_v<IDT, uint32_t>, "IDT must be uint32_t");
	static_assert(std::is_trivially_copyable_v<T>);
	static_assert(MAX_NUM > 0 && (MAX_NUM & (MAX_NUM - 1)) == 0, "MAX_NUM must be a power of 2");

	T items[MAX_NUM];
	IDT openSlots[MAX_NUM];	// Circular buffer
	size_t openSlotsWriter, openSlotsReader;
	size_t numOpen;
	bool isOpen[MAX_NUM];
	IDT gens[MAX_NUM];
	IDT nextSlot;

	void clear() {
		memset(isOpen, 0, sizeof(isOpen));
		memset(gens, 0, sizeof(gens));
		nextSlot = 0;
		openSlotsWriter = openSlotsReader = 0;
		numOpen = 0;
	}
	slotAllocator() { clear(); }

	IDT create(const T *data) {
		if (nextSlot == MAX_NUM && numOpen == 0) return jaw::INVALID_ID;
		IDT newSlot;
		if (nextSlot < MAX_NUM) {
			newSlot = nextSlot++;
		}
		else {
			newSlot = openSlots[openSlotsReader];
			openSlotsReader = (openSlotsReader + 1) & (MAX_NUM-1);
			numOpen--;
			isOpen[newSlot] = false;
		}

		if (data != nullptr) memcpy(items + newSlot, data, sizeof(T));
		else memset(items + newSlot, 0, sizeof(T));

		return (newSlot | gens[newSlot]);
	}

	bool destroy(IDT id) {
		IDT slot = id & (MAX_NUM-1);
		if (slot >= nextSlot || isOpen[slot] || id != (slot | gens[slot])) return false;

		openSlots[openSlotsWriter] = slot;
		openSlotsWriter = (openSlotsWriter + 1) & (MAX_NUM-1);
		numOpen++;
		isOpen[slot] = true;
		assert(gens[slot] + MAX_NUM > gens[slot] && "OVERFLOW");
		gens[slot] += MAX_NUM;
		return true;
	}

	T *idtoptr(IDT id) {
		IDT slot = id & (MAX_NUM-1);
		if (slot >= nextSlot || isOpen[slot] || id != (slot | gens[slot])) return nullptr;

		return items + slot;
	}
};

// The engine provides two arenas by default: util::frameAllocator and state::allocator
struct arenaAllocator {
	void *base, *head, *end;

	// The arena constructor takes the number of bytes to commit.
	// This is the maximum size of the arena, it does not support resizing.
	// Note: real memory usage will not be as high as the commit size right away,
	// the OS will page in memory as it's used.
	// This funciton is not defined inline because it is platform dependent
	arenaAllocator(size_t commitSize);
	~arenaAllocator();

	inline size_t bytesRemaining() const { return (size_t)((char *)end - (char *)head); };

	inline size_t bytesUsed() const { return (size_t)((char *)head - (char *)base); }

	// Allocates exactly this many unaligned, uninitialized bytes
	// Returns nullptr if the arena is out of space
	inline void *allocRaw(size_t bytes) {
		if (bytes > bytesRemaining()) return nullptr;
		void *ret = head;
		head = (char *)head + bytes;
		return ret;
	}

	// Move the head forward such that it's aligned at some boundary
	// Alignment must be a power of 2
	inline void align(size_t alignment) {
		head = (void*)(((uintptr_t)head + alignment - 1) & ~(alignment-1));
	}

	// Allocates enough memory for an aligned array of num elements of type T
	// This memory is not initialized, and the elements are not constructed
	template <typename T>
	inline T *alloc(size_t num) {
		align(alignof(T));
		return (T *)allocRaw(num * sizeof(T));
	}

	// Move the head back upto num bytes
	inline void rewind(size_t num) {
		if (bytesUsed() < num) num = bytesUsed();
		head = (void*)((char*)head - num);
	}

	// Simply resets the arena 
	inline void clear() { head = base; }
};