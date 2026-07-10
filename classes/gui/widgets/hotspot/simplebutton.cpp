 /* The smooth Class Library
  * Copyright (C) 1998-2011 Robert Kausch <robert.kausch@gmx.net>
  *
  * This library is free software; you can redistribute it and/or
  * modify it under the terms of "The Artistic License, Version 2.0".
  *
  * THIS PACKAGE IS PROVIDED "AS IS" AND WITHOUT ANY EXPRESS OR
  * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
  * WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE. */

#include <smooth/gui/widgets/hotspot/simplebutton.h>
#include <smooth/graphics/surface.h>
#include <smooth/basic/setup.h>
#include <smooth/misc/math.h>

const S::Short	 S::GUI::HotspotSimpleButton::classID = S::Object::RequestClassID();

S::GUI::HotspotSimpleButton::HotspotSimpleButton(const Point &iPos, const Size &iSize) : Hotspot(iPos, iSize)
{
	type	= classID;
}

S::GUI::HotspotSimpleButton::~HotspotSimpleButton()
{
}

S::Int S::GUI::HotspotSimpleButton::Paint(Int message)
{
	if (!IsRegistered())	return Error();
	if (!IsVisible())	return Success();

	Surface	*surface = GetDrawSurface();
	Rect	 frame	 = Rect(GetRealPosition(), GetRealSize());
	Int	 radius	 = Math::Round(7 * surface->GetSurfaceDPI() / 96.0);

	surface->StartPaint(frame);

	switch (message)
	{
		case SP_MOUSEIN:
		case SP_MOUSEUP:
		case SP_MOUSEDOWN:
			surface->Box(frame, Setup::HighlightColor, Rect::Outlined | Rect::Rounded, Size(radius, radius));

			break;
		case SP_MOUSEOUT:
			surface->Box(frame, GetBackgroundColor(), Rect::Outlined | Rect::Rounded, Size(radius, radius));

			break;
	}

	surface->EndPaint();

	return Success();
}
