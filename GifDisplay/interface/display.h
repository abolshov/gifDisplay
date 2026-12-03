#ifndef gifDisplay_GifDisplay_display_h
#define gifDisplay_GifDisplay_display_h

#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <set>
#include <vector>

#include "TF1.h"
#include "TGraph.h"
#include "TH2.h"
#include "TPaveText.h"
#include "TString.h"
#include "DataFormats/Provenance/interface/RunLumiEventNumber.h"
#include "gifDisplay/GifDisplay/interface/structForDisplay.h"
// yumeng
#include "TLatex.h"
#include "TObject.h"
#define PI 3.14159265
using namespace std;

typedef pair<GEMDetID, vector<SimHit> > GEMSIMHIT;
typedef pair<GEMDetID, vector<GEMPad> > GEMPAD;
typedef pair<GEMDetID, vector<GEMPadCluster> > GEMCLUSTER;
typedef pair<CSCDetID, vector<SimHit> > SIMHIT;
typedef pair<CSCDetID, vector<Wire> > WIRE;
typedef pair<CSCDetID, vector<Strips> > STRIP;
typedef pair<CSCDetID, vector<Comparator> > COMPARATOR;
typedef pair<CSCDetID, vector<CorrelatedLCT> > CSCIDLCTs;
typedef pair<CSCDetID, vector<SIMTRACK> > SIMTRACK_CONTAINER;

void WireStripDisplay(TString address, CSCDetID id, vector<SIMHIT>& simhits,
                      vector<SIMTRACK>& simtracks, vector<WIRE>& wire,
                      vector<STRIP>& strip, vector<COMPARATOR>& comparator,
                      vector<CSCIDLCTs>& idalcts,
                      vector<CSCIDLCTs>& idalcts_emul,
                      vector<CSCIDLCTs>& idclcts,
                      vector<CSCIDLCTs>& idclcts_emul,
                      vector<CSCIDLCTs>& idlcts, vector<CSCIDLCTs>& idlcts_emul,
                      vector<CSCDetID>& usedChamber, edm::RunNumber_t Run, edm::EventNumber_t Event,
                      bool addEmulation, TString compareA, TString compareB,
                      const vector<RecHitPoint>& rechits,
                      const vector<SegmentLine>& segments,
                      bool plotDataStubBorders, bool drawEmulStubs,
                      bool overlayRecHits, bool recHitPage,
                      bool useRemadeCLCTBX = false, int doDebug = 0);
// CFEB boundaries (dashed, solid at the ME1b/ME1a border) on the current pad
void DrawCFEBBorders(CSCDetID id, int nCFEB, std::vector<TObject*>& objects);
// a small text table for the text pad: optional bold title line, a header row,
// one row per entry (each row in its own colour) and plain note lines below
struct TextTable {
  std::string title;  // "" = no title line
  std::vector<std::string> header;  // column names; empty = notes only
  std::vector<std::vector<std::string> > rows;
  std::vector<int> rowColors;  // one per row
  std::vector<std::string> notes;
};
// draws the tables one below the other in a framed NDC box of the current pad;
// columns are sized to their content and spread over the box width, the font
// shrinks when there are many rows or the columns do not fit
void DrawTables(const std::vector<TextTable>& tables, double x1, double y1,
                double x2, double y2, std::vector<TObject*>& objects);
// CSC segment table (segment colours), key HS/WG on layer 3 in LCT units, and
// the rechit marker legend as a note
TextTable SegmentTable(CSCDetID id, const vector<RecHitPoint>& rechits,
                       const vector<SegmentLine>& segments);
// rec-hit markers and segment lines on a panel; axis: 0 = wire group,
// 1 = strip, 2 = comparator half-strip
// cells of a time-bin histogram (wire/comparator panels): one colour per time
// bin, the time bin written in white, and a colour key in the right margin
void DrawTimeBinCells(TH2F* hist, std::vector<TObject*>& objects);
// ALCT (kind 0) or CLCT (kind 1) boxes, one per stub, on the given layers;
// tagged: hatched with an outline and an "A<i>"/"C<i>" tag in the stub colour,
// otherwise a two-tone (black on white) dashed outline only
void DrawStubBoxes(TH2F* frame, int kind, vector<CorrelatedLCT>& stubs,
                   const std::set<int>& layers, bool tagged,
                   std::vector<TObject*>& objects);
// strip panel cells coloured by max ADC (50-count bands) with a colour key
void DrawADCCells(TH2F* hist, std::vector<TObject*>& objects);
void DrawColorKey(const std::vector<int>& colors,
                  const std::vector<TString>& labels, const char* title,
                  std::vector<TObject*>& objects);
void RecoOverlay(CSCDetID id, int axis, const vector<RecHitPoint>& rechits,
                 const vector<SegmentLine>& segments,
                 std::vector<TObject*>& overlays);
bool ChamberUsedForEventDisplay(CSCDetID id, vector<CSCDetID> usedChamber);
bool GEMChamberUsedForEventDisplay(CSCDetID id, vector<CSCDetID> usedChamber);
void SetSaveNameLegendName(TString& name, TString& legendName, TString address,
                           CSCDetID id, edm::RunNumber_t Run, edm::EventNumber_t Event);
void SaveUsedChamber(CSCDetID id, vector<int> layer_strip,
                     vector<int> layer_wire, vector<int> layer_comparator,
                     vector<CSCDetID>& usedChamber);
void StripDisplay(CSCDetID id, vector<int>& layer_strip, vector<STRIP>& strip,
                  double cfeb[], TH2F* stripDis, TH2F* stripDis_text,
                  TH1F* cfebNotReadOut, TH1F* cfebNotInstall_me21,
                  TH1F* cfebNotInstall_me11);
void SimHitDisplay(CSCDetID id, vector<int>& layer_simhit,
                   vector<SIMHIT>& simhit, TH2F* stripDis, TH2F* stripDis_text,
                   std::vector<TObject*>& simhitLabels);
// yumeng
void SimHitWireDisplay(CSCDetID id, vector<int>& layer_simhit,
                       vector<SIMHIT>& simhit, vector<SIMTRACK>& simtracks,
                       TH2F* wireDis, TH2F* wireDis_text,
                       std::vector<TObject*>& wireLabels);
void MakeOneLayerStripDisplay(int layer, vector<Strips>& s, TH2F* stripDisplay,
                              int option, bool doStagger);
// yumeng
// void MakeOneLayerSimHitDisplay(int layer, vector<SimHit> &s, TH2F*
// stripDisplay, int option, bool doStagger);
void MakeOneLayerSimHitDisplay(int layer, vector<SimHit>& s, TH2F* stripDisplay,
                               int option, bool doStagger,
                               std::vector<TObject*>& simhitLabels);
void MakeOneLayerSimHitWireDisplay(int layer, vector<SimHit>& s,
                                   vector<SIMTRACK>& simtracks,
                                   TH2F* wireDisplay,
                                   std::vector<TObject*>& simhitLabels);
void MakeOneLayerWireDisplay(int layer, vector<Wire>& w, TH2F* wireDisplay);
void MakeOneLayerComparatorDisplay(int layer, vector<Comparator>& c,
                                   TH2F* comparatorDisplay, bool doStagger);
void MakeOneLayerALCT(int layer, TH2F* alctDis, vector<CorrelatedLCT>& alcts);
void MakeOneLayerCLCT(int layer, TH2F* clctDis, vector<CorrelatedLCT>& clcts);
vector<vector<double> > StripHitDisplay(CSCDetID id, vector<int>& layer_strip,
                                        vector<int>& layer_comparator,
                                        vector<STRIP> strip,
                                        vector<COMPARATOR>& comparator,
                                        double cfeb[]);
vector<double> MakeComparatorHitNotReadout(vector<Comparator> c, double cfeb[]);
void SetTitle(TPaveText* pt, TString name);
template <typename T>
string NumberToString(T Number);
void CountCFEB(double cfeb[], vector<Strips> s);
void MakeShadeForComparatorPanel(TH1F* cfebNotReadOut, TH1F* cfebNotInstall,
                                 TH1F* cfebNotReadOut_comparator,
                                 TH1F* cfebNotInstall_comparator_me21,
                                 TH1F* cfebNotInstall_comparator_me11);
void BlockUnreadCFEB(double cfeb[], TH1F* cfebNotReadOut, int nCFEB);
void BlockNotInstalledCFEB(TH1F* cfebNotInstall_me21,
                           TH1F* cfebNotInstall_me11);
void SetHistContour(TH2F* hist, double Min, double Max);
vector<double> MakeStripHit(vector<Strips> sp);
void ShiftStripHits(vector<double>& stripHits, double layer);
void MakeHit1(Strips& s, vector<double>& stripHits);  // deal with strip singlet
void MakeHit2(Strips& s, Strips& sSide,
              vector<double>&
                  stripHits);  // deal with first last fired strip in one layer
void MakeHit3(Strips& s, Strips& sSideL, Strips& sSideR,
              vector<double>& stripHits);
bool IsGoodPeak(Strips& s, Strips& sSideL, Strips& sSideR);
double FindRatio(Strips& s, Strips& sSideL, Strips& sSideR);
bool CheckRight(Strips& s, Strips& sR);
bool CheckLeft(Strips& s, Strips& sL);
template <class T>
vector<int> FindChamberIndex(CSCDetID id, vector<T>& vec);
void WireDisplay(CSCDetID id, vector<int>& layer_wire, vector<WIRE>& wire,
                 TH2F* wireDis, TH2F* wireDis_text, TH2F* alctDis,
                 vector<CorrelatedLCT>& alcts);
// void SetEventDisplayLegend(TString legendName);
void ComparatorDisplay(CSCDetID id, vector<int>& layer_comparator,
                       vector<COMPARATOR>& comparator, TH2F* comparatorDis,
                       TH2F* comparatorDis_text, TH2F* clctDis,
                       vector<CorrelatedLCT>& clcts);
void SetPlotDetail_StripHit(TGraph* stripHitDis);

vector<CorrelatedLCT> findStubsInChamber(CSCDetID id,
                                         vector<CSCIDLCTs> alllcts);

// GEM display part
void GEMPadDisplay(TString address, GEMDetID id, CSCDetID CSCid,
                   vector<GEMSIMHIT>& simhits, vector<GEMPAD>& gempads,
                   vector<GEMCLUSTER>& gemclusters,
                   vector<GEMDetID>& usedChamber, vector<CSCIDLCTs>& alllcts,
                   vector<CSCIDLCTs>& alllcts_emul, edm::RunNumber_t Run, edm::EventNumber_t Event,
                   bool addEmulation, bool doGEMCSC, int doDebug = 0);
void SetSaveNameLegendNameGEM(TString& name, TString& legendName,
                              TString address, GEMDetID id, edm::RunNumber_t Run, edm::EventNumber_t Event);
void GEMSimHitDisplay(GEMDetID id, vector<GEMDetID>& allIds,
                      vector<GEMSIMHIT>& gemsimHits, TH2F* stripDis,
                      int doDebug = 0);
void MakeOneLayerGEMSimHitDisplay(GEMDetID tempId, vector<SimHit>& shs,
                                  TH2F* stripDisplay);
void PadDigiDisplay(GEMDetID id, vector<GEMDetID>& allIds,
                    vector<GEMPAD>& gempads, TH2F* padDis, int doDebug = 0);
void MakeOneLayerGEMPadDisplay(GEMDetID tempId, vector<GEMPad>& pads,
                               TH2F* padDisplay);
vector<GEMPadCluster> findClustersInChamber(GEMDetID id,
                                            vector<GEMCLUSTER>& allcluster);
pair<int, int> EighthStripToPad(int eighthStrip, bool evenChamber, bool ME1a,
                                bool ME1b, string luts_folder);
pair<int, int> HalfStripToPad(int halfStrip, bool evenChamber, bool ME1a,
                              bool ME1b, string luts_folder);
int slopePropagation(int slope, int layer, bool evenChamber, bool ME1a,
                     bool ME1b, string luts_folder);
int WireToRoll(int wireGroup, int layer, bool evenChamber, string luts_folder);
void LCTPropagationDisplay(GEMDetID id, vector<CorrelatedLCT>& lcts,
                           TH2F* extrapLCT, TH2F* unextrapLCT,
                           string luts_folder);

#endif
