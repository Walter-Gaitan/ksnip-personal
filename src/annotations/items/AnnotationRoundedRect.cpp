/*
 * Copyright (C) 2026 Walter Gaitan
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include "AnnotationRoundedRect.h"

namespace kImageAnnotator {

AnnotationRoundedRect::AnnotationRoundedRect(const QPointF &startPosition, const PropertiesPtr &properties) : AbstractAnnotationRect(startPosition, properties)
{
}

AnnotationRoundedRect::AnnotationRoundedRect(const AnnotationRoundedRect &other) : AbstractAnnotationRect(other)
{
}

Tools AnnotationRoundedRect::toolType() const
{
	return Tools::RoundedRect;
}

void AnnotationRoundedRect::updateShape()
{
	// Corner radius grows with the box but stays subtle: 20% of the shorter side, at most 16px
	auto rect = mRect->normalized();
	auto radius = qMin(16.0, qMin(rect.width(), rect.height()) * 0.2);

	QPainterPath path;
	path.addRoundedRect(rect, radius, radius);
	setShape(path);
}

} // namespace kImageAnnotator
