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

#ifndef KIMAGEANNOTATOR_ANNOTATIONROUNDEDRECT_H
#define KIMAGEANNOTATOR_ANNOTATIONROUNDEDRECT_H

#include "AbstractAnnotationRect.h"

namespace kImageAnnotator {

class AnnotationRoundedRect : public AbstractAnnotationRect
{
	Q_OBJECT
public:
	AnnotationRoundedRect(const QPointF &startPosition, const PropertiesPtr &properties);
	AnnotationRoundedRect(const AnnotationRoundedRect &other);
	~AnnotationRoundedRect() override = default;
	Tools toolType() const override;

protected:
	void updateShape() override;
};

} // namespace kImageAnnotator

#endif // KIMAGEANNOTATOR_ANNOTATIONROUNDEDRECT_H
