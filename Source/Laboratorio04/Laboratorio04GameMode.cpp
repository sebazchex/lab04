// Copyright Epic Games, Inc. All Rights Reserved.

#include "Laboratorio04GameMode.h"
#include "Laboratorio04Pawn.h"

ALaboratorio04GameMode::ALaboratorio04GameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ALaboratorio04Pawn::StaticClass();
}

