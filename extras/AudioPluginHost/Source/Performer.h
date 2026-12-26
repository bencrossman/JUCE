#pragma once

#include "../JuceLibraryCode/JuceHeader.h" // For Uuid

#include <string>
#include <vector>
#define XmlAttribute ForteXmlAttribute
#include "ForteEmulator/ForteSDK/XmlArchive.h"
#undef XmlAttribute


extern void TrimRight(std::string& str, const char* chars2remove = " ");
extern void Replace(std::string &result, const std::string& replaceWhat, const std::string& replaceWithWhat);

class Device
{
public:
    int ID;
    std::string Name;
    std::string PluginName;
    std::string InitialStateVST;
    std::string InitialStateAU;
    std::vector<std::vector<std::string>> m_overridePatches;
    void *m_node = NULL;
    void *m_gainNode = NULL;
    void *m_midiFilterNode = NULL;
    void* m_audioInputNode = NULL;
    bool m_usesBanks = false;
    bool m_stereoToMonoWillPhase = false;
    bool m_doesntRespectSoundOff = false;
    bool m_ignoreMidi = false;
    bool m_deleted = false;
    bool m_bypassProblems = false;
    float m_order = 0;

	template<class A>
	void Serialize(A& ar)
	{
		AR(ID, ForteXmlAttribute);
        AR(Name, ForteXmlAttribute);
        AR(PluginName, ForteXmlAttribute);
        if (ar.IsSaving())
        {
            std::string str = InitialStateVST;
            if (InitialStateAU.size())
            {
                str += "|" + InitialStateAU;
            }
            AR(str);
        }
        else
        {
            AR(InitialStateVST);
            int find = InitialStateVST.find("|");
            if (find != -1)
            {
                InitialStateAU = InitialStateVST.substr(find + 1);
                InitialStateVST = InitialStateVST.substr(0, find);
            }
        }

    }
};

enum NoteMode
{
	Normal,
	Limit117,
	DownUpArpeggio,
	Sixteenth,
	DoubleOctave,
	ThreeOctaveArpeggio,
    NoSustain,
    Major3rd
};

class KeyMidiFile
{
public:
    int Note = 0;
    std::string Path;

    template<class A>
    void Serialize (A& ar)
    {
        AR (Note, ForteXmlAttribute);
        AR (Path);
    }
};

class Zone
{
public:
    int DeviceID;
    Device *Device;
    int Bank;
    int Program;
    float Volume;
    bool Solo;
    bool Mute;
    int NoteMode;
    int Transpose;
    int LowKey;
    int HighKey;
    std::string OverrideState;
    std::vector<KeyMidiFile> KeyMidiFiles;

	template<class A>
	void Serialize(A& ar)
	{
        if (ar.IsSaving())
            Solo = false;

		AR(DeviceID, ForteXmlAttribute);
        if (!ar.IsSaving() || Device->m_usesBanks)
		    AR(Bank, ForteXmlAttribute | XmlOptional);

        AR(Program, ForteXmlAttribute);
		AR(Volume, ForteXmlAttribute | XmlOptional);
        AR(Solo, ForteXmlAttribute | XmlOptional);
        AR(Mute, ForteXmlAttribute | XmlOptional);
        AR(NoteMode, ForteXmlAttribute | XmlOptional);
		AR(Transpose, ForteXmlAttribute | XmlOptional);
		AR(LowKey, ForteXmlAttribute | XmlOptional);
        AR(HighKey, ForteXmlAttribute | XmlOptional, 127);
        AR(OverrideState);
        AR(KeyMidiFiles);
    }
};

class PerformanceType
{
public:
    int ID;
    std::string Name;
    float Tempo;
    std::vector<Zone> Zone;

    PerformanceType()
    {
        Tempo = 120; // Starting from empty can have this not set
    }

	template<class A>
	void Serialize(A& ar)
	{
		AR(ID, ForteXmlAttribute);
		AR(Name, ForteXmlAttribute);
		AR(Tempo, ForteXmlAttribute | XmlOptional, 120);
        
        auto oldZone = Zone;
        if (ar.IsSaving()) 
        {
            Zone.clear();
            for (unsigned int i = 0; i < oldZone.size(); ++i)
                if (!oldZone[i].Mute && (!oldZone[i].Device || !oldZone[i].Device->m_deleted))
                    Zone.push_back(oldZone[i]);
        }
		AR(Zone);
        if (ar.IsSaving())
            Zone = oldZone;
	}
};

class Integer
{
public:
    Integer(int id = 0) : ID(id) {}

    int ID;

    template<class A>
    void Serialize(A& ar)
    {
        AR(ID, ForteXmlAttribute);
    }
};

class Song
{
public:
    int ID;
    std::string Name;
    std::vector<Integer> Performance;
    std::vector<PerformanceType*> PerformancePtr;

	template<class A>
	void Serialize(A& ar)
	{
		AR(ID, ForteXmlAttribute);
		AR(Name, ForteXmlAttribute);
		AR(Performance);
	}
};

class SetList
{
public:
	int ID;
    std::string Name;
    std::vector<Song*> SongPtr;
    std::vector<Integer> Song;

	template<class A>
	void Serialize(A& ar)
	{
		AR(ID, ForteXmlAttribute);
		AR(Name, ForteXmlAttribute);
		AR(Song);
	}
};

class RacksType
{
public:
    std::vector<Device> Rack;
    template<class A>
    void Serialize(A& ar)
    {
        if (ar.IsSaving())
        {
            auto oldRack = Rack;
            Rack.clear();
            for (int i = 0; i < oldRack.size(); ++i)
                if (!oldRack[i].m_deleted)
                    Rack.push_back(oldRack[i]);
            sort(Rack.begin(), Rack.end(), [](Device& a, Device& b) { return a.m_order < b.m_order; });
            AR(Rack);
            Rack = oldRack;
        }
        else
        {
            AR(Rack);
            for (int i = 0; i < Rack.size(); ++i)
                Rack[i].m_order = i;
        }
    }
};

class SetListsType
{
public:
    std::vector<SetList> SetList;
    template<class A>
    void Serialize(A& ar)
    {
        AR(SetList);
    }
};

class SongsType
{
public:
    std::vector<Song> Song;
    template<class A>
    void Serialize(A& ar)
    {
        AR(Song);
    }
};

class PerformancesType
{
public:
    std::vector<PerformanceType> Performance;
    template<class A>
    void Serialize(A& ar)
    {
        AR(Performance);
    }
};

class PerformerFile
{
public:

    PerformerFile()
    {
        Racks.Rack.reserve(100);
    }
    SetListsType SetLists;
    RacksType Racks;
    SongsType Songs;
    PerformancesType Performances;
	int CurrentSetListID;

	template<class A>
	void Serialize(A& ar)
	{
		AR(CurrentSetListID, ForteXmlAttribute);
		AR(SetLists);
		AR(Racks);
		AR(Songs);
		AR(Performances);
	}
};

class Performer
{
public:

    Performer()
    {
        TempPerformance.Zone.reserve(100);
    }

    int m_currentPerformanceIndex = 0;
    int m_currentSetlistIndex = 0;
	PerformanceType TempPerformance;

    int GetTotalPerformances();
    void GetPerformanceByIndex(PerformanceType*&, Song *&, int index);
	int GetIndexByPerformance(int songID, int performanceID);

    void Import(const char *file);
    void ResolveIDs();

    template<class A>
    void Serialize(A& ar)
    {
        AR(Root);
        if (!ar.IsSaving())
        {
            AR(TempPerformance); // fill this with default data
            TempPerformance.ID = (int)Uuid().hash();
            TempPerformance.Zone.resize(Root.Racks.Rack.size());
            for (int i = 0; i < TempPerformance.Zone.size(); ++i)
            {
                AR(TempPerformance.Zone[i]);
                TempPerformance.Zone[i].DeviceID = Root.Racks.Rack[i].ID;
                TempPerformance.Zone[i].Device = &Root.Racks.Rack[i];
            }
        }
    }

    PerformerFile Root;
};
