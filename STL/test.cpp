#include <map>
#include <string.h>

typedef struct type_SubscriberISD_tag
{
private:
	typedef std::map<int32_t,int32_t>	VLR_HLR_INVOKEID_MAP;

	static const uint32_t vdbISDLength    = 50000;
	static const uint32_t vdbMaxISDBlocks = 10;
public:
	type_SubscriberISD_tag(){this->reset();}
	void reset()
	{
		ISDLen     				= 0;
		nIsdMsg    				= 0;
		nIsdAckMsg				= 0;
		Type       				= 0;
		nextIsdBufferPos 		= 0;
		incomingUlInvokeId		= 1;
		noneIsdInvokeToVlrOfset = 0;
		vlrHlrInvokeMap.clear();
		memset(&this->ISD, 0, sizeof(this->ISD));
	    memset(&this->ISDSizes, 0, sizeof(this->ISDSizes));
	    memset(&this->InvokeId, 0, sizeof(this->InvokeId));
	    memset(&this->InvokeIdToVlr, 0, sizeof(this->InvokeIdToVlr));
	}

public:

	int32_t					ISDLen;
	int32_t					nIsdMsg;
	int32_t					nIsdAckMsg;
	int32_t					Type;
	int32_t					nextIsdBufferPos;
	int32_t					incomingUlInvokeId;
	int32_t					noneIsdInvokeToVlrOfset;
	int32_t 				ISDSizes[vdbMaxISDBlocks];//10
	int16_t					InvokeId[vdbMaxISDBlocks];
	int16_t					InvokeIdToVlr[vdbMaxISDBlocks];
	VLR_HLR_INVOKEID_MAP	vlrHlrInvokeMap;
	char					ISD[vdbISDLength]; //50000
}type_SubscriberISD;

int main()
{
   type_SubscriberISD_tag tagIsd1;

   tagIsd1.vlrHlrInvokeMap.insert(std::pair<int32_t, int32_t>(100, 10));

   tagIsd1.reset();

   tagIsd1.vlrHlrInvokeMap.insert(std::pair<int32_t, int32_t>(101, 11));

   type_SubscriberISD_tag tagIsd2 = tagIsd1;

   tagIsd2.reset();

   tagIsd2.vlrHlrInvokeMap.insert(std::pair<int32_t, int32_t>(200, 20));
   
   return 0;
}
