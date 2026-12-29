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

namespace draw {
	constexpr size_t MAX_DRAW_SIZE = 30;
	constexpr size_t MAX_QUEUE_SIZE = 4096;
	constexpr size_t MAX_NUM_FONTS = 256;
	constexpr size_t MAX_NUM_BMPS = 256;
	
	void setBackgroundColor(jaw::argb);

/*	-----------------------------------
	Drawing Primitives
*/
	struct line {
		jaw::vec2i p1, p2;
		jaw::argb color;
		uint32_t width;
		float angle;
	};
	static_assert(sizeof(line) <= MAX_DRAW_SIZE);
	static_assert(std::is_trivial_v<line>);
	static_assert(std::is_standard_layout_v<line>);

	struct rect {
		jaw::recti rect;
		jaw::argb color;
		uint32_t width;
		float angle;
	};
	static_assert(sizeof(rect) <= MAX_DRAW_SIZE);
	static_assert(std::is_trivial_v<rect>);
	static_assert(std::is_standard_layout_v<rect>);

	#pragma pack(push, 4)
	// Note: The string this is pointing to must exist past the end of the frame.
	// Memory allocated by util::frameAllocator is guaranteed to be safe here
	struct str {
		jaw::recti rect;
		const char *str;
		jaw::argb color;
		jaw::fontid font;
		float angle;
	};
	#pragma pack(pop)
	static_assert(sizeof(str) <= MAX_DRAW_SIZE);
	static_assert(std::is_trivial_v<str>);
	static_assert(std::is_standard_layout_v<str>);

	struct bmp {
		jaw::bmpid bmp;
		jaw::recti src;
		jaw::recti dest;
		float angle;
		bool mirrorX;
		bool mirrorY;
	};
	static_assert(sizeof(bmp) <= MAX_DRAW_SIZE);
	static_assert(std::is_trivial_v<bmp>);
	static_assert(std::is_standard_layout_v<bmp>);
	
	struct ellipse {
		jaw::ellipse ellipse;
		jaw::argb color;
		uint32_t width;
		float angle;
	};
	static_assert(sizeof(ellipse) <= MAX_DRAW_SIZE);
	static_assert(std::is_trivial_v<ellipse>);
	static_assert(std::is_standard_layout_v<ellipse>);

	enum class type : uint8_t {
		LINE,
		RECT,
		STR,
		BMP,
		ELLIPSE,
		NUM_TYPES
	};

	struct alignas(32) drawCall {
		type t;
		uint8_t z;
		union {
			line line;
			rect rect;
			str str;
			bmp bmp;
			ellipse ellipse;
		};
	};
	static_assert(sizeof(drawCall) == 32);
	static_assert(std::is_trivial_v<drawCall>);
	static_assert(std::is_standard_layout_v<drawCall>);

	// Make a draw call structrue from a primitive's options
	template <typename T>
	drawCall make(const T&, uint8_t z);
	template<>
	drawCall make<line>(const line&, uint8_t z);
	template<>
	drawCall make<rect>(const rect&, uint8_t z);
	template<>
	drawCall make<str>(const str&, uint8_t z);
	template<>
	drawCall make<bmp>(const bmp&, uint8_t z);
	template<>
	drawCall make<ellipse>(const ellipse&, uint8_t z);

	// Submit a drawCall to the render queue
	// The renderer will draw them in submission order, sorted by z
	template <typename T>
	bool enqueue(const T&, uint8_t);
	template<>
	bool enqueue<line>(const line&, uint8_t z);
	template<>
	bool enqueue<rect>(const rect&, uint8_t z);
	template<>
	bool enqueue<str>(const str&, uint8_t z);
	template<>
	bool enqueue<bmp>(const bmp&, uint8_t z);
	template<>
	bool enqueue<ellipse>(const ellipse&, uint8_t z);

	// Copy an array of draw calls into the render queue
	bool enqueueMany(const drawCall*, size_t);

/*	-----------------------------------
	Assets
*/
	struct font {
		const char *name;
		float size;
		bool italic;
		bool bold;
		enum { LEFT, CENTERX, RIGHT } alignx;
		enum { TOP, CENTERY, BOTTOM } aligny;
	};
	static_assert(std::is_trivial_v<font>);

	// Just like with assets loaded by the asset system,
	// these assets live for the lifetime of the engine.

	// Font ID zero is automatically created by the engine: "Courier New" size 10
	jaw::fontid newFont(const font*);	
	inline jaw::fontid newFont(const font &o) { return newFont(&o); }

	// Returns jaw::INVALID_ID on failure
	jaw::bmpid createBmp(jaw::vec2i size);

	// Copies pixels into a bitmap. numPixels MUST equal the width x height of the bitmap
	// This routine is slow compared to others in the API, so better to call as little as needed
	bool writeBmp(jaw::bmpid, const jaw::argb *pixels, size_t numPixels);
	inline bool writeBmp(jaw::bmpid b, const jaw::argb *pixels, jaw::vec2i dim) {
		return writeBmp(b, pixels, dim.product());
	}

	// Quicker than writeBmp because it avoids having to perform alpha multiplication
	// Requires a bitmap that already has premultiplied alpha instead of straight alpha
	bool writeBmpPremultiplied(jaw::bmpid, const jaw::argb *pixels, size_t numPixels);
	inline bool writeBmpPremultiplied(jaw::bmpid b, const jaw::argb *pixels, jaw::vec2i dim) {
		return writeBmpPremultiplied(b, pixels, dim.product());
	}

	// Creates a BMP in the same way as createBmp, but that is usable with draw::tobmp
	jaw::bmpid createRenderableBmp(jaw::vec2i size);

	// Immediately render to bitmap target for later use
	template <typename T>
	bool tobmp(const T&, jaw::bmpid);
	template<>
	bool tobmp<line>(const line&, jaw::bmpid bmp);
	template<>
	bool tobmp<rect>(const rect&, jaw::bmpid bmp);
	template<>
	bool tobmp<str>(const str&, jaw::bmpid);
	template<>
	bool tobmp<bmp>(const bmp&, jaw::bmpid);
	template<>
	bool tobmp<ellipse>(const ellipse&, jaw::bmpid);
}