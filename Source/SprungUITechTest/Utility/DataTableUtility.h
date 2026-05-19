// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

namespace DataTableUtility
{
	template <typename T>
	inline TArray<T> ReadRows(UDataTable* DataTable)
	{
		TArray<T> Results;
		if (!IsValid(DataTable))
		{
			UE_LOG(LogTemp, Warning,
			       TEXT("DataTableUtility::ReadRows — null or invalid DataTable."));
			return Results;
		}

		static const FString ContextString(TEXT("DataTableUtility::ReadRows"));
		TArray<T*> Rows;
		DataTable->GetAllRows<T>(ContextString, Rows);
		Results.Reserve(Rows.Num());

		for (const T* Row : Rows)
		{
			if (Row) { Results.Add(*Row); }
		}

		return Results;
	}
}
