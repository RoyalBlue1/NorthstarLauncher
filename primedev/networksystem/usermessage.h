#pragma once

#include "server/r2server.h"



struct UserMessageSender {
	struct CRecipientFilter
	{
		char unknown[58];
	};

	CRecipientFilter filter;
	UserMessageSender(const CBasePlayer* player = nullptr);
	~UserMessageSender();

	bool m_bMessageStarted;

	void StartMessage(const char* messageType);
	void EndMessage();


	void WriteString(const char* pszValue);
	
	void WriteFloat(float fValue);
	void WriteBitAngle(float fValue);
	void WriteVec3Normal(Vector3* pfValue);
	void WriteBitCoord(float fValue);
	void WriteVec3Coord(Vector3* pfValue);

	void WriteBool(bool bValue);
	void WriteChar(char cValue);
	void WriteByte(char cValue);
	void WriteBits(uint32_t* puValue,int size);
	void WriteHandle(CBaseEntity* ent);
	void WriteEntity(short hValue);
	void WriteSShort(short sValue);
	void WriteUShort(short uValue);
	void WriteLong(int iValue);

	void WriteSBitLong(int iValue, int bitSize);
	void WriteUBitLong(uint32_t uValue,int bitSize);

};


void RegisterUserMessage(const char* typeName);
