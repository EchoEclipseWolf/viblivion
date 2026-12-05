#include "OBSE/obse_prefix.h"
#pragma once

#include "OBSE/CommandTable.h"

extern CommandInfo kCommandInfo_GetAllPathNodes;		// for testing
extern CommandInfo kCommandInfo_IsPathNodeDisabled;
extern CommandInfo kCommandInfo_SetPathNodeDisabled;
extern CommandInfo kCommandInfo_GetPathNodePos;
extern CommandInfo kCommandInfo_SetPathNodePreferred;	// WIP
extern CommandInfo kCommandInfo_GetAllPathEdges;		// for testing
extern CommandInfo kCommandInfo_PathEdgeExists;
extern CommandInfo kCommandInfo_SetPathEdgeExists;		// WIP, may not be practical
extern CommandInfo kCommandInfo_GetPathNodeLinkedRef;

extern CommandInfo kCommandInfo_GetPathNodesInRadius;
extern CommandInfo kCommandInfo_GetPathNodesInRect;
int SetAttachedPathEdge(UInt32 cell, UInt32 point, UInt32 other, UInt32 target, bool enabled);
