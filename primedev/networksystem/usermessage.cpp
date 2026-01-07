#include "usermessage.h"



void(__fastcall* CRecipientFilter__Construct)(UserMessageSender::CRecipientFilter* self);
void(__fastcall* CRecipientFilter__Destruct)(UserMessageSender::CRecipientFilter* self);
void(__fastcall* CRecipientFilter__AddAllPlayers)(UserMessageSender::CRecipientFilter* self);
void(__fastcall* CRecipientFilter__AddRecipient)(UserMessageSender::CRecipientFilter* self, const CBasePlayer* player);
void(__fastcall* CRecipientFilter__MakeReliable)(UserMessageSender::CRecipientFilter* self);

void(__fastcall* UserMessageBegin)(UserMessageSender::CRecipientFilter* filter, const char* messagename);
void(__fastcall* MessageEnd)();

void (__fastcall* MessageWriteString)(const char* pszValue);

void (__fastcall* MessageWriteFloat)(float fValue);
void (__fastcall* MessageWriteBitAngle)(float fValue);
void (__fastcall* MessageWriteVec3Normal)(Vector3* pfValue);
void (__fastcall* MessageWriteBitCoord)(float fValue);
void (__fastcall* MessageWriteVec3Coord)(Vector3* pfValue);

void (__fastcall* MessageWriteBool)(bool bValue);
void (__fastcall* MessageWriteChar)(char cValue);
void (__fastcall* MessageWriteByte)(char cValue);
void (__fastcall* MessageWriteBits)(uint32_t* puValue,int size);
void (__fastcall* MessageWriteHandle)(CBaseEntity* ent);
void (__fastcall* MessageWriteEntity)(short hValue);
void (__fastcall* MessageWriteSShort)(short sValue);
void (__fastcall* MessageWriteUShort)(short uValue);
void (__fastcall* MessageWriteLong)(int iValue);

void (__fastcall* MessageWriteSBitLong)(int iValue, int bitSize);
void (__fastcall* MessageWriteUBitLong)(uint32_t uValue,int bitSize);

void (__fastcall* RegisterUserMessageType)();

UserMessageSender::UserMessageSender(const CBasePlayer* pPlayer) {
	CRecipientFilter__Construct(&filter);
	if (pPlayer!=nullptr) {
		CRecipientFilter__AddRecipient(&filter,pPlayer);
	}
	else {
		CRecipientFilter__AddAllPlayers(&filter);
	}
	CRecipientFilter__MakeReliable(&filter);
}

UserMessageSender::~UserMessageSender() {
	if(m_bMessageStarted)
		EndMessage();
	CRecipientFilter__Destruct(&filter);
}


void UserMessageSender::StartMessage(const char* messageType) {
	if(m_bMessageStarted)return;
	m_bMessageStarted = true;
	UserMessageBegin(&filter,messageType);
}

void UserMessageSender::EndMessage() {
	if(!m_bMessageStarted)return;
	MessageEnd();
	m_bMessageStarted = false;
}


void UserMessageSender::WriteString(const char* pszValue) {
	if(!m_bMessageStarted)return;
	MessageWriteString(pszValue);
}

void UserMessageSender::WriteFloat(float fValue){
	if(!m_bMessageStarted)return;
	MessageWriteFloat(fValue);
}

void UserMessageSender::WriteBitAngle(float fValue){
	if(!m_bMessageStarted)return;
	MessageWriteBitAngle(fValue);
}

void UserMessageSender::WriteVec3Normal(Vector3* pfValue){
	if(!m_bMessageStarted)return;
	MessageWriteVec3Normal(pfValue);
}

void UserMessageSender::WriteBitCoord(float fValue){
	if(!m_bMessageStarted)return;
	MessageWriteBitCoord(fValue);
}
void UserMessageSender::WriteVec3Coord(Vector3* pfValue) {
	if(!m_bMessageStarted)return;
	MessageWriteVec3Coord(pfValue);
}

void UserMessageSender::WriteBool(bool bValue) {
	if(!m_bMessageStarted)return;
	MessageWriteBool(bValue);
}
void UserMessageSender::WriteChar(char cValue) {
	if(!m_bMessageStarted)return;
	MessageWriteChar(cValue);
}

void UserMessageSender::WriteByte(char cValue){
	if(!m_bMessageStarted)return;
	MessageWriteByte(cValue);
}

void UserMessageSender::WriteBits(uint32_t* puValue,int size){
	if(!m_bMessageStarted)return;
	MessageWriteBits(puValue,size);
}

void UserMessageSender::WriteHandle(CBaseEntity* ent){
	if(!m_bMessageStarted)return;
	MessageWriteHandle(ent);
}

void UserMessageSender::WriteEntity(short hValue){
	if(!m_bMessageStarted)return;
	MessageWriteEntity(hValue);
}

void UserMessageSender::WriteSShort(short sValue){
	if(!m_bMessageStarted)return;
	MessageWriteSShort(sValue);
}

void UserMessageSender::WriteUShort(short uValue){
	if(!m_bMessageStarted)return;
	MessageWriteUShort(uValue);
}

void UserMessageSender::WriteLong(int iValue){
	if(!m_bMessageStarted)return;
	MessageWriteLong(iValue);
}

void UserMessageSender::WriteSBitLong(int iValue, int bitSize){
	if(!m_bMessageStarted)return;
	MessageWriteSBitLong(iValue,bitSize);
}
void UserMessageSender::WriteUBitLong(uint32_t uValue,int bitSize){
	if(!m_bMessageStarted)return;
	MessageWriteUBitLong(uValue,bitSize);
}

ON_DLL_LOAD("server.dll", ServerUserMessage, (CModule module))
{

	CRecipientFilter__Construct = module.Offset(0x1E9440).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*)>();
	CRecipientFilter__Destruct = module.Offset(0x1E9700).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*)>();
	CRecipientFilter__AddAllPlayers = module.Offset(0x1E9940).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*)>();
	CRecipientFilter__AddRecipient = module.Offset(0x1E9B30).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*, const CBasePlayer*)>();
	CRecipientFilter__MakeReliable = module.Offset(0x1EA4E0).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*)>();

	UserMessageBegin = module.Offset(0x15C520).RCast<void(__fastcall*)(UserMessageSender::CRecipientFilter*, const char*)>();
	MessageEnd = module.Offset(0x158880).RCast<void(__fastcall*)()>();

	MessageWriteString = module.Offset(0x158D00).RCast<void(__fastcall*)(const char* pszValue)>();

	MessageWriteFloat = module.Offset(0x158BF0).RCast<void(__fastcall*)(float fValue)>();
	MessageWriteBitAngle = module.Offset(0x1588B0).RCast<void(__fastcall*)(float fValue)>();
	MessageWriteVec3Normal = module.Offset(0x158900).RCast<void(__fastcall*)(Vector3* pfValue)>();
	MessageWriteBitCoord = module.Offset(0x158B10).RCast<void(__fastcall*)(float fValue)>();
	MessageWriteVec3Coord = module.Offset(0x158DA0).RCast<void(__fastcall*)(Vector3* pfValue)>();

	MessageWriteBool = module.Offset(0x158A00).RCast<void(__fastcall*)(bool bValue)>();
	MessageWriteChar = module.Offset(0x158AD0).RCast<void(__fastcall*)(char cValue)>();
	MessageWriteByte = module.Offset(0x158A90).RCast<void(__fastcall*)(char cValue)>();
	MessageWriteBits = module.Offset(0x1589B0).RCast<void(__fastcall*)(uint32_t* puValue,int size)>();
	MessageWriteHandle = module.Offset(0x158B60).RCast<void(__fastcall*)(CBaseEntity* ent)>();
	MessageWriteEntity = module.Offset(0x158BB0).RCast<void(__fastcall*)(short hValue)>();
	MessageWriteSShort = module.Offset(0x158CC0).RCast<void(__fastcall*)(short sValue)>();
	MessageWriteUShort = module.Offset(0x158E20).RCast<void(__fastcall*)(short uValue)>();
	MessageWriteLong = module.Offset(0x158C30).RCast<void(__fastcall*)(int iValue)>();

	MessageWriteSBitLong = module.Offset(0x158C70).RCast<void(__fastcall*)(int iValue, int bitSize)>();
	MessageWriteUBitLong = module.Offset(0x158D40).RCast<void(__fastcall*)(uint32_t uValue,int bitSize)>();
}


