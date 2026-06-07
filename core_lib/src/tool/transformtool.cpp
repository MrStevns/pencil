/*

Pencil2D - Traditional Animation Software
Copyright (C) 2005-2007 Patrick Corrieri & Pascal Naidon
Copyright (C) 2012-2020 Matthew Chiawen Chang

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; version 2 of the License.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

*/
#include "transformtool.h"

#include "editor.h"
#include "scribblearea.h"
#include "selectionmanager.h"

TransformTool::TransformTool(QObject* parent) : BaseTool(parent)
{

}

TransformTool::~TransformTool()
{
}

void TransformTool::setShowSelectionInfo(bool enabled)
{
    toolProperties().setBaseValue(TransformToolProperties::SHOWSELECTIONINFO_ENABLED, enabled);
    emit showSelectionInfoChanged(enabled);

    mEditor->updateFrame();
}

void TransformTool::setAntiAliasingEnabled(bool enabled)
{
    toolProperties().setBaseValue(TransformToolProperties::ANTI_ALIASING_ENABLED, enabled);
    emit antiAliasingChanged(enabled);
}

bool TransformTool::enteringThisTool()
{
    auto options = SelectionPainterOptions();
    options.enabled = true;
    options.showHandles = true;
    options.showSelectionInfo = transformSettings().showSelectionInfoEnabled();
    mScribbleArea->setSelectionOverlayOptions(options);

    return BaseTool::enteringThisTool();
}

bool TransformTool::leavingThisTool()
{
    auto options = SelectionPainterOptions();
    options.enabled = mEditor->select()->somethingSelected();
    options.showHandles = false;
    options.showSelectionInfo = false;
    mScribbleArea->setSelectionOverlayOptions(options);

    return BaseTool::leavingThisTool();
}
