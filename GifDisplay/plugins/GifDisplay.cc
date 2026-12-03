// # -*- C++ -*-
//  system include files
#include <memory>

// user include files
#include <DataFormats/GeometrySurface/interface/LocalError.h>
#include <DataFormats/Provenance/interface/EventID.h>
#include <Geometry/CSCGeometry/interface/CSCGeometry.h>
#include <Geometry/Records/interface/MuonGeometryRecord.h>
#include <RecoMuon/Records/interface/MuonRecoGeometryRecord.h>

#include "CommonTools/UtilAlgos/interface/TFileService.h"
#include "CondFormats/AlignmentRecord/interface/GlobalPositionRcd.h"
#include "DataFormats/CSCDigi/interface/CSCALCTDigi.h"
#include "DataFormats/CSCDigi/interface/CSCALCTDigiCollection.h"
#include "DataFormats/CSCDigi/interface/CSCCLCTDigi.h"
#include "DataFormats/CSCDigi/interface/CSCCLCTDigiCollection.h"
#include "DataFormats/CSCDigi/interface/CSCComparatorDigi.h"
#include "DataFormats/CSCDigi/interface/CSCComparatorDigiCollection.h"
#include "DataFormats/CSCDigi/interface/CSCCorrelatedLCTDigi.h"
#include "DataFormats/CSCDigi/interface/CSCCorrelatedLCTDigiCollection.h"
#include "DataFormats/CSCDigi/interface/CSCStripDigi.h"
#include "DataFormats/CSCDigi/interface/CSCStripDigiCollection.h"
#include "DataFormats/CSCDigi/interface/CSCWireDigi.h"
#include "DataFormats/CSCDigi/interface/CSCWireDigiCollection.h"
#include "DataFormats/CSCRecHit/interface/CSCRecHit2D.h"
#include "DataFormats/Common/interface/Handle.h"
#include "DataFormats/GEMDigi/interface/GEMPadDigi.h"
#include "DataFormats/MuonDetId/interface/MuonSubdetId.h"
#include "DataFormats/GEMDigi/interface/GEMPadDigiCluster.h"
#include "DataFormats/GEMDigi/interface/GEMPadDigiClusterCollection.h"
#include "DataFormats/GEMDigi/interface/GEMPadDigiCollection.h"
#include "DataFormats/TrackReco/interface/Track.h"
#include "DataFormats/TrackReco/interface/TrackFwd.h"
#include "FWCore/Framework/interface/ConsumesCollector.h"
#include "FWCore/Framework/interface/ESHandle.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Utilities/interface/InputTag.h"
#include "Geometry/CommonDetUnit/interface/GeomDet.h"
#include "Geometry/CommonDetUnit/interface/GlobalTrackingGeometry.h"
#include "Geometry/Records/interface/GlobalTrackingGeometryRecord.h"
#include "SimDataFormats/Track/interface/SimTrack.h"
#include "SimDataFormats/Track/interface/SimTrackContainer.h"
#include "SimDataFormats/TrackingHit/interface/PSimHitContainer.h"
// add ME0 in future!

#include <TGClient.h>
#include <TRootEmbeddedCanvas.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "CondFormats/Alignment/interface/Alignments.h"
#include "CondFormats/CSCObjects/interface/CSCDBCrosstalk.h"
#include "CondFormats/CSCObjects/interface/CSCDBGains.h"
#include "CondFormats/CSCObjects/interface/CSCDBNoiseMatrix.h"
#include "CondFormats/CSCObjects/interface/CSCDBPedestals.h"
#include "CondFormats/DataRecord/interface/CSCDBCrosstalkRcd.h"
#include "CondFormats/DataRecord/interface/CSCDBGainsRcd.h"
#include "CondFormats/DataRecord/interface/CSCDBNoiseMatrixRcd.h"
#include "CondFormats/DataRecord/interface/CSCDBPedestalsRcd.h"
#include "DataFormats/CLHEP/interface/AlgebraicObjects.h"
#include "DataFormats/CSCRecHit/interface/CSCRecHit2D.h"
#include "DataFormats/CSCRecHit/interface/CSCRecHit2DCollection.h"
#include "DataFormats/CSCRecHit/interface/CSCSegmentCollection.h"
#include "Geometry/CSCGeometry/interface/CSCChamber.h"
#include "Geometry/CSCGeometry/interface/CSCLayer.h"
#include "DataFormats/GeometryVector/interface/GlobalPoint.h"
#include "DataFormats/GeometryVector/interface/GlobalVector.h"
#include "DataFormats/GeometryVector/interface/LocalPoint.h"
#include "DataFormats/GeometryVector/interface/LocalVector.h"
#include "DataFormats/L1GlobalMuonTrigger/interface/L1MuGMTReadoutCollection.h"
#include "DataFormats/L1GlobalMuonTrigger/interface/L1MuGMTReadoutRecord.h"
#include "DataFormats/MuonDetId/interface/CSCDetId.h"
#include "DataFormats/MuonDetId/interface/CSCIndexer.h"
#include "DataFormats/MuonDetId/interface/GEMDetId.h"
#include "DataFormats/MuonDetId/interface/ME0DetId.h"
#include "DataFormats/MuonDetId/interface/RPCDetId.h"
#include "DataFormats/MuonReco/interface/Muon.h"
#include "DataFormats/MuonReco/interface/MuonFwd.h"
#include "DataFormats/TrackReco/interface/Track.h"
#include "DataFormats/TrackReco/interface/TrackFwd.h"
#include "Geometry/CSCGeometry/interface/CSCChamber.h"
#include "Geometry/CSCGeometry/interface/CSCGeometry.h"
#include "Geometry/CSCGeometry/interface/CSCLayer.h"
#include "Geometry/CSCGeometry/interface/CSCLayerGeometry.h"
#include "Geometry/CommonDetUnit/interface/GlobalTrackingGeometry.h"
#include "Geometry/GEMGeometry/interface/GEMChamber.h"
#include "Geometry/GEMGeometry/interface/GEMGeometry.h"
#include "Geometry/Records/interface/GlobalTrackingGeometryRecord.h"
#include "Geometry/Records/interface/MuonGeometryRecord.h"
#include "SimDataFormats/TrackingHit/interface/PSimHitContainer.h"
#include "TBranch.h"
#include "TCanvas.h"
#include "TF1.h"
#include "TFile.h"
#include "TGraph.h"
#include "TH1D.h"
#include "TH1F.h"
#include "TH1I.h"
#include "TH2D.h"
#include "TPad.h"
#include "TProfile.h"
#include "TProfile2D.h"
#include "TStyle.h"
#include "TTree.h"

// #include "Gif.h"
#include "gifDisplay/GifDisplay/interface/display.h"
// ##include "../interface/display.h"
//  class declaration
//

// If the analyzer does not use TFileService, please remove
// the template argument to the base class so the class inherits
// from  edm::one::EDAnalyzer<> and also remove the line from
// constructor "usesResource("TFileService");"
// This will improve performance in multithreaded jobs.

class GifDisplay : public edm::one::EDAnalyzer<edm::one::SharedResources> {
 public:
  explicit GifDisplay(const edm::ParameterSet&);
  ~GifDisplay();

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);

 private:
  virtual void beginJob() override;
  virtual void analyze(const edm::Event&, const edm::EventSetup&) override;
  virtual void endJob() override;

  void fillALCT(edm::Handle<CSCALCTDigiCollection> digicollection,
                vector<CSCIDLCTs>& alct_container);
  // eventBX >= 0: also store fullBX and the remade BX (data CLCTs only)
  void fillCLCT(edm::Handle<CSCCLCTDigiCollection> digicollection,
                vector<CSCIDLCTs>& clct_container, int eventBX = -1);
  void fillCorrLCT(edm::Handle<CSCCorrelatedLCTDigiCollection> digicollection,
                   vector<CSCIDLCTs>& lct_container);
  void fillGEMCluster(GEMPadDigiClusterCollection gemclusters,
                      vector<GEMCLUSTER>& gemcluster_container);
  // ----------member data ---------------------------
  // edm::InputTag stripDigiTag;
  // edm::InputTag wireDigiTag;
  // edm::InputTag comparatorDigiTag;
  edm::EDGetTokenT<edm::PSimHitContainer> simHitTagSrc;
  edm::EDGetTokenT<edm::PSimHitContainer> gemsimHitTagSrc;
  edm::EDGetTokenT<edm::SimTrackContainer> simTrackTagSrc;

  edm::EDGetTokenT<CSCWireDigiCollection> wireDigiTagSrc;
  edm::EDGetTokenT<CSCStripDigiCollection> stripDigiTagSrc;
  edm::EDGetTokenT<CSCComparatorDigiCollection> compDigiTagSrc;
  edm::EDGetTokenT<CSCALCTDigiCollection> alctDigiTagSrc;
  edm::EDGetTokenT<CSCCLCTDigiCollection> clctDigiTagSrc;
  edm::EDGetTokenT<CSCCorrelatedLCTDigiCollection> corrlctDigiTagSrc;

  edm::EDGetTokenT<GEMPadDigiCollection> gemPadTagSrc;
  edm::EDGetTokenT<GEMPadDigiClusterCollection> gemPadClusterTagSrc;

  edm::EDGetTokenT<CSCALCTDigiCollection> alctDigiTagSrc_emul;
  edm::EDGetTokenT<CSCCLCTDigiCollection> clctDigiTagSrc_emul;
  edm::EDGetTokenT<CSCCorrelatedLCTDigiCollection> corrlctDigiTagSrc_emul;

  edm::EDGetTokenT<CSCRecHit2DCollection> cscRecHitTagSrc;
  edm::EDGetTokenT<CSCSegmentCollection> cscSegmentTagSrc;
  edm::EDGetTokenT<reco::MuonCollection> muonTagSrc;

  edm::ESGetToken<CSCGeometry, MuonGeometryRecord> cscToken_;
  edm::ESGetToken<GEMGeometry, MuonGeometryRecord> gemToken_;

  // edm::InputTag compDigiTag;
  // edm::InputTag cscRecHitTag;
  // edm::InputTag cscSegTag;
  // edm::InputTag saMuonTag;
  // edm::InputTag l1aTag;
  // edm::InputTag alctDigiTag;
  // edm::InputTag clctDigiTag;
  // edm::InputTag corrlctDigiTag;
  // edm::InputTag hltTag;

  // std::string theRootFileName,pdf;
  std::string eventDisplayDir;
  std::string compareA;
  std::string compareB;
  std::vector<double> eventList;
  std::vector<int> runList;
  std::vector<int> endcapList;
  std::vector<int> stationList;
  std::vector<int> ringList;
  std::vector<int> chamberList;
  std::string eventlistFile;

  // std::string chamberType;

  int doDebug;
  bool addEmulation;
  bool addSimHits;
  bool addRecHits;
  bool overlayRecHits;       // rechits on the hit panels, else on a 2nd page
  bool addRecoMuons;         // global muon of each segment in the segment table
  bool plotDataStubBorders;  // dashed data-stub outlines with emulator boxes
  bool drawEmulStubs;        // emulator (not data) stubs as boxes on the panels
  bool useRemadeCLCTBX;      // data CLCT table rows also show the remade BX
  bool doGEMDisplay;
  bool doGEMCSC;
};

//
// constants, enums and typedefs
//

//
// static data member definitions
//

//
// constructors and destructor
//
GifDisplay::GifDisplay(const edm::ParameterSet& iConfig)

{
  // now do what ever initialization is needed
  // theRootFileName=
  // iConfig.getUntrackedParameter<std::string>("rootFileName");
  /*std::cout<<theRootFileName.c_str()<<"\n";
  pdf=theRootFileName+".pdf";
  fout=new TFile(theRootFileName.c_str(),"RECREATE");
  fout->cd();
  */
  // cscRecHitTag  = iConfig.getParameter<edm::InputTag>("cscRecHitTag");
  // stripDigiTag  = iConfig.getParameter<edm::InputTag>("stripDigiTag");
  // wireDigiTag  = iConfig.getParameter<edm::InputTag>("wireDigiTag");
  // comparatorDigiTag =
  // iConfig.getParameter<edm::InputTag>("comparatorDigiTag");
  simHitTagSrc = consumes<edm::PSimHitContainer>(
      iConfig.getUntrackedParameter<edm::InputTag>("simHitTagSrc")),
  gemsimHitTagSrc = consumes<edm::PSimHitContainer>(
      iConfig.getUntrackedParameter<edm::InputTag>("gemsimHitTagSrc")),
  simTrackTagSrc = consumes<edm::SimTrackContainer>(
      iConfig.getUntrackedParameter<edm::InputTag>("simTrackTagSrc")),
  wireDigiTagSrc = consumes<CSCWireDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("wireDigiTagSrc")),
  stripDigiTagSrc = consumes<CSCStripDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("stripDigiTagSrc")),
  compDigiTagSrc = consumes<CSCComparatorDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("compDigiTagSrc")),
  // alctDigiTag = iConfig.getParameter<edm::InputTag>("alctDigiTag");
      alctDigiTagSrc = consumes<CSCALCTDigiCollection>(
          iConfig.getUntrackedParameter<edm::InputTag>("alctDigiTagSrc"));
  clctDigiTagSrc = consumes<CSCCLCTDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("clctDigiTagSrc"));
  corrlctDigiTagSrc = consumes<CSCCorrelatedLCTDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("corrlctDigiTagSrc"));
  gemPadTagSrc = consumes<GEMPadDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("gemPadTagSrc"));
  gemPadClusterTagSrc = consumes<GEMPadDigiClusterCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("gemPadClusterTagSrc"));

  alctDigiTagSrc_emul = consumes<CSCALCTDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("alctDigiTagSrc_Emul"));
  clctDigiTagSrc_emul = consumes<CSCCLCTDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("clctDigiTagSrc_Emul"));
  corrlctDigiTagSrc_emul = consumes<CSCCorrelatedLCTDigiCollection>(
      iConfig.getUntrackedParameter<edm::InputTag>("corrlctDigiTagSrc_Emul"));

  addRecHits = iConfig.getUntrackedParameter<bool>("addRecHits", false);
  overlayRecHits = iConfig.getUntrackedParameter<bool>("overlayRecHits", true);
  plotDataStubBorders =
      iConfig.getUntrackedParameter<bool>("plotDataStubBorders", true);
  drawEmulStubs = iConfig.getUntrackedParameter<bool>("drawEmulStubs", false);
  useRemadeCLCTBX =
      iConfig.getUntrackedParameter<bool>("useRemadeCLCTBX", false);
  if (addRecHits) {
    cscRecHitTagSrc = consumes<CSCRecHit2DCollection>(
        iConfig.getUntrackedParameter<edm::InputTag>(
            "cscRecHitTagSrc", edm::InputTag("csc2DRecHits")));
    cscSegmentTagSrc = consumes<CSCSegmentCollection>(
        iConfig.getUntrackedParameter<edm::InputTag>(
            "cscSegmentTagSrc", edm::InputTag("cscSegments")));
  }
  addRecoMuons =
      addRecHits && iConfig.getUntrackedParameter<bool>("addRecoMuons", false);
  if (addRecoMuons)
    muonTagSrc = consumes<reco::MuonCollection>(
        iConfig.getUntrackedParameter<edm::InputTag>(
            "muonTagSrc", edm::InputTag("muons1stStep")));

  eventDisplayDir = iConfig.getUntrackedParameter<std::string>(
      "eventDisplayDir",
      "/home/mhl/public_html/2017/20171025_cscSeg/eventdisplay/");
  eventlistFile =
      iConfig.getUntrackedParameter<std::string>("eventList", "eventList.txt");
  std::cout << "Eventlist file " << eventlistFile << " outfolder "
            << eventDisplayDir
            << (addEmulation ? " addEmulation" : " NOEmulation") << std::endl;
  compareA = iConfig.getUntrackedParameter<std::string>("compareA", "Data");
  compareB = iConfig.getUntrackedParameter<std::string>("compareB", "Emul");
  // eventlistFile = "eventList.txt";
  // chamberType = iConfig.getUntrackedParameter<std::string>("chamberType",
  // "11");
  doDebug = iConfig.getUntrackedParameter<int>("debug", 0);
  addEmulation = iConfig.getUntrackedParameter<bool>("addEmulation", false);
  addSimHits = iConfig.getUntrackedParameter<bool>("addSimHits", false);
  doGEMDisplay = iConfig.getUntrackedParameter<bool>("doGEMDisplay", false);
  doGEMCSC = iConfig.getUntrackedParameter<bool>("doGEMCSC", false);

  cscToken_ = consumesCollector().esConsumes<CSCGeometry, MuonGeometryRecord>();
  gemToken_ = consumesCollector().esConsumes<GEMGeometry, MuonGeometryRecord>();

  // vector<CSCDetID> chamberList;
  // chamberList.clear();
  endcapList.clear();
  stationList.clear();
  ringList.clear();
  chamberList.clear();
  eventList.clear();
  runList.clear();
  //==========================Get event list for display================
  ifstream file(eventlistFile);
  while (file) {
    string line;
    if (not getline(file, line)) break;
    istringstream is(line);
    // while (is) {

    int run;
    is >> run;
    runList.push_back(run);

    double event;
    is >> event;
    eventList.push_back(event);

    int endcap;
    is >> endcap;
    endcapList.push_back(endcap);

    int station;
    is >> station;
    stationList.push_back(station);

    int ring;
    is >> ring;
    ringList.push_back(ring);

    int chamber;
    is >> chamber;
    chamberList.push_back(chamber);
    if (doDebug > 1)
      cout << "Eventlist: run " << run << " event " << event << " endcap "
           << endcap << " station " << station << " ring " << ring
           << " chamber " << chamber << endl;
  }
}

GifDisplay::~GifDisplay() {
  // do anything here that needs to be done at desctruction time
  // (e.g. close files, deallocate resources etc.)
}

//
// member functions
//

// ------------ method called for each event  ------------
void GifDisplay::analyze(const edm::Event& iEvent,
                         const edm::EventSetup& iSetup) {
  using namespace edm;
  using namespace std;

  edm::ESHandle<CSCGeometry> cscGeom;
  cscGeom = &iSetup.getData(cscToken_);
  edm::ESHandle<GEMGeometry> gemGeom;
  gemGeom = &iSetup.getData(gemToken_);
  // iSetup.get<MuonGeometryRecord>().get(cscGeom);
  // edm::EventId evId=iEvent.id();
  // unsigned int time=iEvent.time().unixTime();

  edm::RunNumber_t Run;
  edm::EventNumber_t Event;
  Run = iEvent.id().run();
  Event = iEvent.id().event();

  vector<SIMHIT> simhit_container;
  vector<GEMSIMHIT> gemsimhit_container;
  vector<SIMTRACK> simtrack_container;
  vector<GEMPAD> gempad_container;
  vector<GEMCLUSTER> gemcluster_container;
  vector<WIRE> wire_container;
  vector<STRIP> strip_container;
  vector<COMPARATOR> com_container;
  // vector<CSCALCTDigi> alct_container;
  // vector<CSCCLCTDigi> clct_container;
  vector<CSCIDLCTs> alct_container;
  vector<CSCIDLCTs> alct_emul_container;
  vector<CSCIDLCTs> clct_container;
  vector<CSCIDLCTs> clct_emul_container;
  vector<CSCIDLCTs> lct_container;
  vector<CSCIDLCTs> lct_emul_container;

  if (doDebug > 0)
    cout << "this run " << Run << " this Event " << Event << endl;
  if (find(runList.begin(), runList.end(), Run) == runList.end()) return;
  if (find(eventList.begin(), eventList.end(), Event) == eventList.end())
    return;

  if (doDebug > 2) cout << "start to process this event " << Event << std::endl;

  //========================== PSimHits ========================
  if (addSimHits) {
    edm::Handle<edm::PSimHitContainer> simHits;

    try {
      iEvent.getByToken(simHitTagSrc, simHits);
      bool simMuOnly_ = false;
      if (doDebug > 1)
        cout << "Event " << Event << " collecting simHits " << endl;
      for (const auto& sh : *simHits.product()) {
        // std::cout << "sh=" << sh << "\n";
        // std::cout <<
        // "====================================================\n";

        int pdgid = sh.particleType();
        if (simMuOnly_ && std::abs(pdgid) != 13) continue;
        CSCDetId id(sh.detUnitId());  // layer id
        CSCDetID tmpID;
        SimHit tmpSH;

        tmpID.Endcap = id.endcap();
        tmpID.Ring = id.ring();  //==4 ? 1 : id.ring();
        tmpID.Station = id.station();
        tmpID.Chamber = id.chamber();
        tmpID.Layer = id.layer();

        const LocalPoint& lp = sh.entryPoint();
        const auto& layerG(cscGeom->layer(sh.detUnitId())->geometry());
        int nearestWire(layerG->nearestWire(lp));
        tmpSH.WireGroup = layerG->wireGroup(nearestWire);
        tmpSH.Strip = id.ring() == 4 ? layerG->nearestStrip(lp) + 64
                                     : layerG->nearestStrip(lp);
        tmpSH.PdgId = abs(pdgid);
        tmpSH.Stripf = layerG->strip(lp);
        tmpSH.TrackID = sh.trackId();
        tmpSH.OriginalTrackID = sh.originalTrackId();
        tmpSH.ProcessType = sh.processType();
        tmpSH.EventId = sh.eventId().event();
        tmpSH.BunchCrossing = sh.eventId().bunchCrossing();

        auto entry = sh.entryPoint();
        auto exit = sh.exitPoint();
        tmpSH.EntryX = entry.x();  // cm?
        tmpSH.EntryY = entry.y();
        tmpSH.EntryZ = entry.z();
        tmpSH.ExitX = exit.x();
        tmpSH.ExitY = exit.y();
        tmpSH.ExitZ = exit.z();
        tmpSH.ThetaAtEntry = sh.thetaAtEntry();  // rad?
        tmpSH.PhiAtEntry = sh.phiAtEntry();
        tmpSH.Pabs = sh.pabs();              // GeV?
        tmpSH.EnergyLoss = sh.energyLoss();  // GeV?
        tmpSH.TimeofFlight = sh.tof();       // ns?
        tmpSH.ParticleType = sh.particleType();
        tmpSH.DetUnitId = sh.detUnitId();

        // cout <<"chamber "<< id <<" CSC simhit pdgid "<< pdgid <<" wg "<<
        // tmpSH.WireGroup <<" strip "<< tmpSH.Strip << endl;
        bool found = false;
        for (auto& idsh : simhit_container) {
          if (idsh.first == tmpID) {
            idsh.second.emplace_back(tmpSH);
            found = true;
            // cout <<"found exsit id "<< tmpID <<" size of simhits "<<
            // idsh.second.size() << std::endl;
            break;
          }
        }
        if (not found) {
          // cout <<"add new id to  simhit_container "<< id << endl;
          SIMHIT id_simhit_tmp;
          id_simhit_tmp.first = tmpID;
          id_simhit_tmp.second.push_back(tmpSH);
          simhit_container.push_back(id_simhit_tmp);
        }
      }

      // GEM SimHits
      edm::Handle<edm::PSimHitContainer> gemsimHits;
      iEvent.getByToken(gemsimHitTagSrc, gemsimHits);
      if (doDebug > 1)
        cout << "Event " << Event << " collecting gem simHits " << endl;
      for (const auto& sh : *gemsimHits.product()) {
        int pdgid = sh.particleType();
        if (simMuOnly_ && std::abs(pdgid) != 13) continue;
        const GEMDetId& id(sh.detUnitId());  // layer id
        GEMDetID tmpID;
        SimHit tmpSH;  // SimHit for GEM/CSC

        tmpID.Endcap = id.region();  //-1 or +1
        tmpID.Ring = id.ring();      //==4 ? 1 : id.ring();
        tmpID.Station = id.station();
        tmpID.Chamber = id.chamber();
        tmpID.Layer = id.layer();
        tmpID.Roll = id.roll();

        const LocalPoint& lp = sh.entryPoint();
        const auto& etaPart(gemGeom->etaPartition(GEMDetId(sh.detUnitId())));
        tmpSH.Stripf = etaPart->strip(lp);
        tmpSH.Strip = int(etaPart->strip(lp) + 0.5);
        tmpSH.PdgId = abs(pdgid);
        tmpSH.TrackID = sh.trackId();
        bool found = false;
        for (auto& idsh : gemsimhit_container) {
          if (idsh.first == tmpID) {
            idsh.second.emplace_back(tmpSH);
            found = true;
            // cout <<"found exsit id "<< tmpID <<" size of simhits "<<
            // idsh.second.size() << std::endl;
            break;
          }
        }
        if (not found) {
          // cout <<"add new id to  simhit_container "<< id << endl;
          GEMSIMHIT id_simhit_tmp;
          id_simhit_tmp.first = tmpID;
          id_simhit_tmp.second.push_back(tmpSH);
          gemsimhit_container.push_back(id_simhit_tmp);
        }
      }

    } catch (cms::Exception&) {
      std::cout << " failed to find CSC/GEM simhits, ignore " << std::endl;
    }
  }

  //========================== SimTracks ========================
  if (addSimHits) {
    edm::Handle<edm::SimTrackContainer> simTracks;

    try {
      iEvent.getByToken(simTrackTagSrc, simTracks);
      if (doDebug > 1)
        cout << "Event " << Event << " collecting simTracks " << endl;

      for (const auto& st : *simTracks.product()) {
        SIMTRACK tmpST;

        tmpST.type = st.type();
        tmpST.trackId = st.trackId();
        tmpST.vertIndex = st.vertIndex();
        // tmpST.isPrimary = st.isPrimary();
        tmpST.genpartIndex = st.genpartIndex();

        // CoreSimTrack properties
        auto momentum = st.momentum();
        tmpST.momentumX = momentum.x();
        tmpST.momentumY = momentum.y();
        tmpST.momentumZ = momentum.z();
        tmpST.momentumMag = momentum.mag();
        tmpST.charge = st.charge();

        // Boundary crossing information
        tmpST.crossedBoundary = st.crossedBoundary();
        if (st.crossedBoundary()) {
          auto posAtBoundary = st.getPositionAtBoundary();
          tmpST.positionAtBoundaryX = posAtBoundary.x();
          tmpST.positionAtBoundaryY = posAtBoundary.y();
          tmpST.positionAtBoundaryZ = posAtBoundary.z();

          auto momAtBoundary = st.getMomentumAtBoundary();
          tmpST.momentumAtBoundaryX = momAtBoundary.x();
          tmpST.momentumAtBoundaryY = momAtBoundary.y();
          tmpST.momentumAtBoundaryZ = momAtBoundary.z();

          tmpST.idAtBoundary = st.getIDAtBoundary();
        }

        // Additional track information
        // tmpST.isFromBackScattering = st.isFromBackScattering();

        // Tracker surface information
        auto trackerPos = st.trackerSurfacePosition();
        tmpST.trackerSurfacePositionX = trackerPos.x();
        tmpST.trackerSurfacePositionY = trackerPos.y();
        tmpST.trackerSurfacePositionZ = trackerPos.z();

        auto trackerMom = st.trackerSurfaceMomentum();
        tmpST.trackerSurfaceMomentumX = trackerMom.x();
        tmpST.trackerSurfaceMomentumY = trackerMom.y();
        tmpST.trackerSurfaceMomentumZ = trackerMom.z();

        simtrack_container.push_back(tmpST);

        if (doDebug > 2) {
          cout << "SIMTRACK: " << tmpST << endl;
        }
      }

    } catch (cms::Exception&) {
      std::cout << " failed to find simtracks, ignore " << std::endl;
    }
  }

  if (doDebug > 2 and addSimHits) {
    // for (auto id_sh : simhit_container)
    //    cout <<"CSC simtcontainer id "<< id_sh.first <<" size "<<
    //    id_sh.second.size() << endl;
    for (auto id_sh : gemsimhit_container)
      cout << "GEM simtcontainer id " << id_sh.first << " size "
           << id_sh.second.size() << endl;
  }

  //========================== WIRES ========================
  edm::Handle<CSCWireDigiCollection> wires;
  iEvent.getByToken(wireDigiTagSrc, wires);

  if (doDebug > 1)
    cout << "Event " << Event << " collecting wire digi " << endl;
  for (CSCWireDigiCollection::DigiRangeIterator wi = wires->begin();
       wi != wires->end(); wi++) {
    CSCDetId id = (CSCDetId)(*wi).first;
    std::vector<CSCWireDigi>::const_iterator wireIt = (*wi).second.first;
    std::vector<CSCWireDigi>::const_iterator lastWire = (*wi).second.second;

    CSCDetID tmpID;
    WIRE tmpWIRE;

    tmpID.Endcap = id.endcap();
    tmpID.Ring = id.ring();  //==4 ? 1 : id.ring();
    tmpID.Station = id.station();
    tmpID.Chamber = id.chamber();
    tmpID.Layer = id.layer();

    for (; wireIt != lastWire; ++wireIt) {
      Wire tmpWG;

      tmpWG.WireGroup = wireIt->getWireGroup();
      tmpWG.TimeBin = wireIt->getTimeBin();
      tmpWG.NumberTimeBin = int((wireIt->getTimeBinsOn()).size());

      tmpWIRE.second.push_back(tmpWG);
      if (doDebug > 2) cout << id << endl;
      if (doDebug > 2)
        cout << "wg: " << tmpWG.WireGroup << ", time: " << tmpWG.TimeBin
             << endl;

    }  // all wires

    tmpWIRE.first = tmpID;
    wire_container.push_back(tmpWIRE);
  }  // all layers for wires

  //========================== STRIPS ========================

  // edm::Handle<CSCStripDigiCollection> strips;
  // iEvent.getByLabel(stripDigiTag,strips);
  // edm::EDGetTokenT<CSCStripDigiCollection> s_token =
  // consumes<CSCStripDigiCollection>(stripDigiTag);
  edm::Handle<CSCStripDigiCollection> strips;
  // iEvent.getByLabel(wireDigiTag,wires);
  iEvent.getByToken(stripDigiTagSrc, strips);

  if (doDebug > 1)
    cout << "Event " << Event << " collecting strip digi " << endl;
  for (CSCStripDigiCollection::DigiRangeIterator si = strips->begin();
       si != strips->end(); si++) {
    CSCDetId id = (CSCDetId)(*si).first;
    std::vector<CSCStripDigi>::const_iterator stripIt = (*si).second.first;
    std::vector<CSCStripDigi>::const_iterator lastStrip = (*si).second.second;

    CSCDetID tmpID;
    STRIP tmpSTRIP;

    tmpID.Endcap = id.endcap();
    tmpID.Ring = id.ring();  //==4 ? 1 : id.ring();//if me11a, set its ring=1
    tmpID.Station = id.station();
    tmpID.Chamber = id.chamber();
    tmpID.Layer = id.layer();

    for (; stripIt != lastStrip; ++stripIt) {
      Strips tmpSP;

      tmpSP.Strip = stripIt->getStrip();
      if (id.ring() == 4)
        tmpSP.Strip += 64;  // for now ME11A only shift 2cfeb, BECAUSE GIF ME11A
                            // ONLY HAS dcfeb 1,5,7

      std::vector<int> myADCVals = stripIt->getADCCounts();
      int adcTotal, maxADC, adcMaxTime;
      double ped = 0.5 * (myADCVals[0] + myADCVals[1]);

      adcTotal = 0;
      maxADC = 0;
      adcMaxTime = 0;

      // cout << tmpID.Layer << ", strip: " << tmpSP.Strip << endl;
      // cout << myADCVals[0] << " " << myADCVals[1] << endl;

      for (int i = 2; i < int(myADCVals.size()); i++) {
        double tmpADC = myADCVals[i] - ped;
        adcTotal += tmpADC;

        // cout << myADCVals[i] - ped << " " ;
        if (tmpADC > maxADC && tmpADC > 13.3) {
          maxADC = tmpADC;
          adcMaxTime = i;
        }

      }  // loop over all 6 time bins for each strip, from 2 to 7
      // cout << endl;

      if (doDebug > 2) cout << id << endl;
      if (doDebug > 2 && maxADC > 0)
        cout << "strip: " << tmpSP.Strip << ", adc: " << maxADC << endl;

      tmpSP.ADCTotal = adcTotal;
      tmpSP.MaxADC = maxADC;
      tmpSP.ADCMaxTime = adcMaxTime;

      tmpSTRIP.second.push_back(tmpSP);
    }

    tmpSTRIP.first = tmpID;
    strip_container.push_back(tmpSTRIP);

  }  // strip collection

  //==========COMPARATOR=========================

  // edm::Handle<CSCComparatorDigiCollection> comparators;
  // iEvent.getByLabel(comparatorDigiTag,comparators);
  // edm::EDGetTokenT<CSCComparatorDigiCollection> c_token =
  // consumes<CSCComparatorDigiCollection>(comparatorDigiTag);
  edm::Handle<CSCComparatorDigiCollection> comparators;
  // iEvent.getByLabel(wireDigiTag,wires);
  iEvent.getByToken(compDigiTagSrc, comparators);

  if (doDebug > 1)
    cout << "Event " << Event << " collecting comparator digi " << endl;
  for (CSCComparatorDigiCollection::DigiRangeIterator com =
           comparators->begin();
       com != comparators->end(); com++) {
    CSCDetId id = (CSCDetId)(*com).first;

    std::vector<CSCComparatorDigi>::const_iterator comparatorIt =
        (*com).second.first;
    std::vector<CSCComparatorDigi>::const_iterator lastComparator =
        (*com).second.second;

    CSCDetID tmpID;

    COMPARATOR tmpCOMPARATOR;

    tmpID.Endcap = id.endcap();
    tmpID.Ring = id.ring();  // ? 1 : id.ring();
    tmpID.Station = id.station();
    tmpID.Chamber = id.chamber();
    tmpID.Layer = id.layer();

    for (; comparatorIt != lastComparator; ++comparatorIt) {
      Comparator tmpCOM;

      tmpCOM.Strip = comparatorIt->getStrip();
      if (id.ring() == 4)
        tmpCOM.Strip += 64;  // gif for now, same reason as strip
      tmpCOM.TimeBin = comparatorIt->getTimeBin();
      tmpCOM.ComparatorNumber = comparatorIt->getComparator();
      if (id.ring() == 4) tmpCOM.ComparatorNumber += 128;
      if (doDebug > 2) cout << id << endl;
      if (doDebug > 2)
        cout << "strip: " << tmpCOM.Strip
             << ", comparator: " << tmpCOM.ComparatorNumber << endl;
      tmpCOMPARATOR.second.push_back(tmpCOM);
    }

    tmpCOMPARATOR.first = tmpID;
    com_container.push_back(tmpCOMPARATOR);

  }  // comparator collection

  if (doDebug > 1)
    cout << "Event " << Event << " collecting  GEMPadDigi " << endl;
  edm::Handle<GEMPadDigiCollection> gempads_;
  iEvent.getByToken(gemPadTagSrc, gempads_);
  // GEM pads only exist when simMuonGEMPadDigis runs (emulator path); data has none
  GEMPadDigiCollection gempads;
  if (gempads_.isValid())
    gempads = *gempads_.product();
  else if (doDebug > 0)
    cout << "Event " << Event << " no GEMPadDigi collection, skip GEM pads"
         << endl;

  for (auto it = gempads.begin(); it != gempads.end(); ++it) {
    const GEMDetId& id = (*it).first;
    GEMDetID tmpID;

    tmpID.Endcap = id.region();
    tmpID.Ring = id.ring();  // ? 1 : id.ring();
    tmpID.Station = id.station();
    tmpID.Chamber = id.chamber();
    tmpID.Layer = id.layer();
    tmpID.Roll = id.roll();

    GEMPAD tmpGEMPAD;
    tmpGEMPAD.first = tmpID;
    const auto& padsvec = (*it).second;
    for (auto pad = padsvec.first; pad != padsvec.second; ++pad) {
      GEMPad tmpPad;
      tmpPad.Pad = pad->pad();
      tmpPad.TimeBin = pad->bx();
      if (doDebug > 1) cout << id << endl;
      if (doDebug > 1)
        cout << " gempad: " << tmpPad.Pad << ", bx: " << tmpPad.TimeBin << endl;
      tmpGEMPAD.second.push_back(tmpPad);
    }
    gempad_container.push_back(tmpGEMPAD);
  }

  if (doDebug > 1)
    cout << "Event " << Event << " collecting  ALCT/CLCT/LCT " << endl;
  // ALCT
  edm::Handle<CSCALCTDigiCollection> alcts;
  iEvent.getByToken(alctDigiTagSrc, alcts);
  fillALCT(alcts, alct_container);

  // CLCT
  edm::Handle<CSCCLCTDigiCollection> clcts;
  iEvent.getByToken(clctDigiTagSrc, clcts);
  // remade data CLCT BX uses the event's bunch crossing (L1A BX from the FED
  // header) as BX_
  if (useRemadeCLCTBX && doDebug > 0)
    cout << "Event " << Event << " bunchCrossing() = " << iEvent.bunchCrossing()
         << " (BX_ for the remade CLCT BX)" << endl;
  fillCLCT(clcts, clct_container,
           useRemadeCLCTBX ? iEvent.bunchCrossing() : -1);

  // LCT
  edm::Handle<CSCCorrelatedLCTDigiCollection> lcts;
  iEvent.getByToken(corrlctDigiTagSrc, lcts);
  fillCorrLCT(lcts, lct_container);

  // GEMCluster
  edm::Handle<GEMPadDigiClusterCollection> gemclusters;
  iEvent.getByToken(gemPadClusterTagSrc, gemclusters);
  if (doDebug > 1)
    cout << "Event " << Event << " collecting  GEMClusters " << endl;
  if (gemclusters.isValid())
    fillGEMCluster(*gemclusters.product(), gemcluster_container);
  else if (doDebug > 0)
    cout << "Event " << Event
         << " no GEMPadDigiCluster collection, skip GEM clusters" << endl;

  // ALCT
  edm::Handle<CSCALCTDigiCollection> alcts_emul;
  // CLCT
  edm::Handle<CSCCLCTDigiCollection> clcts_emul;
  // LCT
  edm::Handle<CSCCorrelatedLCTDigiCollection> lcts_emul;
  if (addEmulation) {
    if (doDebug > 1)
      cout << "Event " << Event << " collecting Emulated ALCT/CLCT/LCT "
           << endl;
    try {
      iEvent.getByToken(alctDigiTagSrc_emul, alcts_emul);
      fillALCT(alcts_emul, alct_emul_container);

      iEvent.getByToken(clctDigiTagSrc_emul, clcts_emul);
      fillCLCT(clcts_emul, clct_emul_container);

      iEvent.getByToken(corrlctDigiTagSrc_emul, lcts_emul);
      fillCorrLCT(lcts_emul, lct_emul_container);
    } catch (cms::Exception&) {
      std::cout << " failed to emulated trigger primitives, ignore "
                << std::endl;
      addEmulation = false;
    }
  }

  //========================== CSC RecHits and Segments ========================
  // keyed by the displayed chamber (ME1a, ring 4, is shown together with ring 1)
  std::map<CSCDetId, vector<RecHitPoint>> rechit_map;
  std::map<CSCDetId, vector<SegmentLine>> segment_map;
  if (addRecHits) {
    auto displayChamber = [](const CSCDetId& id) {
      int ring = (id.station() == 1 && id.ring() == 4) ? 1 : id.ring();
      return CSCDetId(id.endcap(), id.station(), ring, id.chamber());
    };

    //------------------------------ Reco muons ------------------------------
    // CSC hits of each muon's global and standalone track. In both tracks the
    // CSC hits are whole segments (chamber DetId, layer 0) copied from
    // cscSegments, so a segment is on muon i's global track if a CSC hit of
    // globalTrack() has the segment's DetId and local position (within
    // 1e-3 cm). Several global muons: the first (lowest index) is shown and
    // muNGlobal counts them. Not on any global track but on the standalone
    // (outerTrack) track of muon i: muSA = i.
    using HitList = std::vector<std::pair<CSCDetId, LocalPoint>>;
    std::vector<HitList> muGlbHits, muStaHits;
    edm::Handle<reco::MuonCollection> muons;
    if (addRecoMuons) {
      iEvent.getByToken(muonTagSrc, muons);
      if (!muons.isValid()) {
        cout << "Event " << Event << " no reco::Muon collection, skip muons"
             << endl;
      } else {
        auto cscHits = [](const reco::TrackRef& trk) {
          HitList out;
          if (trk.isNull() || !trk->extra().isAvailable()) return out;
          for (auto it = trk->recHitsBegin(); it != trk->recHitsEnd(); ++it) {
            if (!(*it)->isValid()) continue;
            const DetId id = (*it)->geographicalId();
            if (id.det() != DetId::Muon || id.subdetId() != MuonSubdetId::CSC)
              continue;
            out.emplace_back(CSCDetId(id), (*it)->localPosition());
          }
          return out;
        };
        for (unsigned int imu = 0; imu < muons->size(); imu++) {
          const reco::Muon& mu = (*muons)[imu];
          muGlbHits.push_back(mu.isGlobalMuon() ? cscHits(mu.globalTrack())
                                                : HitList());
          muStaHits.push_back(mu.isStandAloneMuon() ? cscHits(mu.outerTrack())
                                                    : HitList());
          if (doDebug > 0) {
            cout << "Event " << Event << " muon " << imu << " glb "
                 << mu.isGlobalMuon() << " sta " << mu.isStandAloneMuon()
                 << " trk " << mu.isTrackerMuon() << " pt " << mu.pt();
            if (mu.isGlobalMuon())
              cout << " glbPt " << mu.globalTrack()->pt() << " q "
                   << mu.globalTrack()->charge() << " eta "
                   << mu.globalTrack()->eta();
            cout << " CSC hits glb " << muGlbHits.back().size() << " sta "
                 << muStaHits.back().size() << endl;
          }
        }
      }
    }
    auto onTrack = [](const HitList& hits, const CSCDetId& id,
                      const LocalPoint& lp) {
      for (const auto& h : hits)
        if (h.first == id && std::abs(h.second.x() - lp.x()) < 1e-3 &&
            std::abs(h.second.y() - lp.y()) < 1e-3)
          return true;
      return false;
    };

    // segments first, so rechits used by a segment can be flagged
    std::vector<std::pair<CSCDetId, LocalPoint>> segmentHits;
    edm::Handle<CSCSegmentCollection> segments;
    iEvent.getByToken(cscSegmentTagSrc, segments);
    if (segments.isValid()) {
      for (const auto& seg : *segments) {
        const CSCDetId segId = seg.cscDetId();
        const CSCChamber* chamber = cscGeom->chamber(segId);
        if (chamber == nullptr) continue;
        const GlobalPoint gp = chamber->toGlobal(seg.localPosition());
        const GlobalVector gd = chamber->toGlobal(seg.localDirection());

        SegmentLine line;
        line.nHits = seg.nRecHits();
        line.chi2 = seg.chi2();
        line.ndof = seg.degreesOfFreedom();
        for (int l = 1; l <= 6; l++) {
          const CSCLayer* layer = chamber->layer(l);
          const LocalPoint lp0 = layer->toLocal(gp);
          const LocalVector ld = layer->toLocal(gd);
          if (std::abs(ld.z()) < 1e-6) continue;
          // crossing of the segment line with the layer plane (local z = 0)
          const double t = -lp0.z() / ld.z();
          const LocalPoint lp(lp0.x() + t * ld.x(), lp0.y() + t * ld.y(), 0.);
          const auto* layerG = layer->geometry();
          line.layer.push_back(l);
          line.strip.push_back(layerG->strip(lp) + (segId.ring() == 4 ? 64 : 0));
          // fractional wire group: interpolate linearly in local y between the
          // centre of the nearest wire group and the neighbour on the side of
          // lp (inward neighbour at the edges, i.e. extrapolate), so a straight
          // segment is drawn straight on the wire panel (an integer WG makes a
          // step at each WG boundary). f == wg exactly at the WG centre.
          const int wg = layerG->wireGroup(layerG->nearestWire(lp));
          const int nWG = layerG->numberOfWireGroups();
          const double y0 = layerG->yOfWireGroup(wg, lp.x());
          int nb = (wg < nWG) ? wg + 1 : wg - 1;
          double y1 = layerG->yOfWireGroup(nb, lp.x());
          if ((lp.y() - y0) * (y1 - y0) < 0) {  // lp is on the other side
            const int other = 2 * wg - nb;
            if (other >= 1 && other <= nWG) {
              nb = other;
              y1 = layerG->yOfWireGroup(nb, lp.x());
            }
          }
          double fwg = wg;
          if (nb >= 1 && nb <= nWG && std::abs(y1 - y0) > 1e-6)
            fwg = wg + (nb - wg) * (lp.y() - y0) / (y1 - y0);
          line.wireGroup.push_back(fwg);
          line.wireGroupInt.push_back(wg);
          if (doDebug > 1)
            cout << "Segment " << segId << " layer " << l << " local y "
                 << lp.y() << " WG " << wg << " fractional WG " << fwg << endl;
        }
        if (addRecoMuons && muons.isValid()) {
          line.muChecked = true;
          const LocalPoint segPos = seg.localPosition();
          for (unsigned int imu = 0; imu < muGlbHits.size(); imu++) {
            if (!onTrack(muGlbHits[imu], segId, segPos)) continue;
            if (line.muNGlobal++ > 0) continue;
            const reco::TrackRef glb = (*muons)[imu].globalTrack();
            line.muIndex = imu;
            line.muPt = glb->pt();
            line.muCharge = glb->charge();
            line.muEta = glb->eta();
          }
          for (unsigned int imu = 0; imu < muStaHits.size() &&
                                     line.muIndex < 0 && line.muSA < 0;
               imu++)
            if (onTrack(muStaHits[imu], segId, segPos)) line.muSA = imu;
          if (doDebug > 0)
            cout << "Event " << Event << " segment " << segId << " nHits "
                 << line.nHits << " global muon " << line.muIndex << " (of "
                 << line.muNGlobal << ") SA muon " << line.muSA << endl;
        }
        segment_map[displayChamber(segId)].push_back(line);
        for (const auto& hit : seg.specificRecHits())
          segmentHits.emplace_back(hit.cscDetId(), hit.localPosition());
      }
    } else if (doDebug > 0) {
      cout << "Event " << Event << " no CSCSegment collection, skip segments"
           << endl;
    }

    edm::Handle<CSCRecHit2DCollection> recHits;
    iEvent.getByToken(cscRecHitTagSrc, recHits);
    if (recHits.isValid()) {
      for (const auto& hit : *recHits) {
        const CSCDetId id = hit.cscDetId();
        const LocalPoint lp = hit.localPosition();
        RecHitPoint point;
        point.layer = id.layer();
        point.strip = cscGeom->layer(id)->geometry()->strip(lp) +
                      (id.ring() == 4 ? 64 : 0);
        point.wireGroup = hit.hitWire();
        point.onSegment = false;
        for (const auto& sh : segmentHits) {
          if (sh.first == id && std::abs(sh.second.x() - lp.x()) < 1e-4 &&
              std::abs(sh.second.y() - lp.y()) < 1e-4) {
            point.onSegment = true;
            break;
          }
        }
        rechit_map[displayChamber(id)].push_back(point);
      }
    } else if (doDebug > 0) {
      cout << "Event " << Event << " no CSCRecHit2D collection, skip rechits"
           << endl;
    }
  }

  // make event display
  vector<CSCDetID> usedChamber;
  vector<GEMDetID> usedGEMChamber;  // neighbor GEM chamber

  // if (Event < 500){//find(eventList.begin(), eventList.end(), Event) !=
  // eventList.end()){ if (find(eventList.begin(), eventList.end(), Event) !=
  // eventList.end()){

  for (int i = 0; i < int(eventList.size()); i++) {
    if (i >= 1000) continue;

    double eventL = eventList[i];
    int endcapL = endcapList[i];
    int stationL = stationList[i];
    int ringL = ringList[i];
    int chamberL = chamberList[i];

    if (Event != eventL) continue;

    CSCDetID tmpId;
    tmpId.Endcap = endcapL;
    tmpId.Station = stationL;
    tmpId.Ring = ringL;
    tmpId.Chamber = chamberL;

    if (doDebug > 0)
      cout << "Start to display event " << eventL << " " << tmpId << endl;

    std::cout << "clct_container.size()=" << clct_container.size() << ", "
              << "clct_emul_container.size()=" << clct_emul_container.size() << std::endl;

    std::cout << "lct_container.size()=" << lct_container.size() << ", "
              << "lct_emul_container.size()=" << lct_emul_container.size() << std::endl;

    std::cout << "alct_container.size()=" << alct_container.size() << ", "
              << "alct_emul_container.size()=" << alct_emul_container.size() << std::endl;


    WireStripDisplay(eventDisplayDir, tmpId, simhit_container,
                     simtrack_container, wire_container, strip_container,
                     com_container, alct_container, alct_emul_container,
                     clct_container, clct_emul_container, lct_container,
                     lct_emul_container, usedChamber, Run, Event, addEmulation,
                     compareA, compareB,
                     rechit_map[CSCDetId(endcapL, stationL, ringL, chamberL)],
                     segment_map[CSCDetId(endcapL, stationL, ringL, chamberL)],
                     plotDataStubBorders, drawEmulStubs,
                     addRecHits && overlayRecHits,
                     addRecHits && !overlayRecHits, useRemadeCLCTBX);
    // if (stationL == 1 and (ringL== 1 or ringL==2))
    if (doGEMDisplay and stationL == 1 and (ringL == 1)) {  // only GE11 now
      if (doDebug)
        cout << "doGEMdisplay, station  " << stationL << " endcap " << endcapL
             << " chamber " << chamberL << endl;
      GEMDetID gemId;
      gemId.Endcap = endcapL == 1 ? 1 : -1;
      gemId.Station = stationL;
      gemId.Ring = ringL;
      gemId.Chamber = chamberL;
      gemId.Layer = 0;  // for superchamber
      gemId.Roll = -1;  // for superchamber
      GEMPadDisplay(eventDisplayDir, gemId, tmpId, gemsimhit_container,
                    gempad_container, gemcluster_container, usedGEMChamber,
                    lct_container, lct_emul_container, Run, Event, addEmulation,
                    doGEMCSC, doDebug);
    }
  }

#ifdef THIS_IS_AN_EVENT_EXAMPLE
  Handle<ExampleData> pIn;
  iEvent.getByLabel("example", pIn);
#endif

#ifdef THIS_IS_AN_EVENTSETUP_EXAMPLE
  ESHandle<SetupData> pSetup;
  iSetup.get<SetupRecord>().get(pSetup);
#endif
}  // end of main analyze()

void GifDisplay::fillALCT(edm::Handle<CSCALCTDigiCollection> digicoll,
                          vector<CSCIDLCTs>& alct_container) {
  for (CSCALCTDigiCollection::DigiRangeIterator j = digicoll->begin();
       j != digicoll->end(); j++) {
    const CSCALCTDigiCollection::Range& range = (*j).second;
    const CSCDetId& idLCT = (*j).first;

    CSCIDLCTs tmpidlcts;
    CSCDetID tmpID;

    tmpID.Endcap = idLCT.endcap();
    tmpID.Ring = idLCT.ring();  // ? 1 : id.ring();
    tmpID.Station = idLCT.station();
    tmpID.Chamber = idLCT.chamber();
    tmpID.Layer = idLCT.layer();

    tmpidlcts.first = tmpID;

    for (CSCALCTDigiCollection::const_iterator digiIt = range.first;
         digiIt != range.second; ++digiIt) {
      if (!digiIt->isValid()) continue;
      CorrelatedLCT tmplct;
      tmplct.keyWG = digiIt->getKeyWG();
      tmplct.quality = digiIt->getQuality();
      tmplct.pattern = digiIt->getCollisionB();
      tmplct.BX = digiIt->getBX();
      tmpidlcts.second.push_back(tmplct);

      if (doDebug > 2) cout << "fillALCT " << idLCT << endl;
      if (doDebug > 2) {
        cout << "ALCT strip: " << tmplct.keyStrip;
        cout << " keyWG: " << tmplct.keyWG;
        cout << " pattern: " << tmplct.pattern;
        cout << " quality: " << tmplct.quality << endl;
      }
    }
    alct_container.push_back(tmpidlcts);
  }
}

void GifDisplay::fillCLCT(edm::Handle<CSCCLCTDigiCollection> digicoll,
                          vector<CSCIDLCTs>& clct_container, int eventBX) {
  for (CSCCLCTDigiCollection::DigiRangeIterator j = digicoll->begin();
       j != digicoll->end(); j++) {
    const CSCCLCTDigiCollection::Range& range = (*j).second;
    const CSCDetId& idLCT = (*j).first;

    CSCIDLCTs tmpidlcts;
    CSCDetID tmpID;

    tmpID.Endcap = idLCT.endcap();
    tmpID.Ring = idLCT.ring();  // ? 1 : id.ring();
    tmpID.Station = idLCT.station();
    tmpID.Chamber = idLCT.chamber();
    tmpID.Layer = idLCT.layer();

    tmpidlcts.first = tmpID;

    for (CSCCLCTDigiCollection::const_iterator digiIt = range.first;
         digiIt != range.second; ++digiIt) {
      if (!digiIt->isValid()) continue;
      CorrelatedLCT tmplct;
      tmplct.keyStrip = digiIt->getKeyStrip();
      tmplct.quality = digiIt->getQuality();
      tmplct.pattern = digiIt->getPattern();
      tmplct.BX = digiIt->getBX();
      tmplct.CC = digiIt->getCompCode();
      tmplct.run3_pattern = digiIt->getRun3Pattern();
      if (eventBX >= 0) {
        // 163 = L1-TMB offset, 3 = ANCHOR-BX, 2 = PreTrigger; folded into
        // (-1782, 1782] with the orbit length 3564: the pre-trigger BXN can be
        // at the end of the previous orbit (seen: fullBX 3496-3498 with
        // bunchCrossing 99 gave 3565-3567 instead of 1-3)
        tmplct.fullBX = digiIt->getFullBX();
        tmplct.remadeBX = tmplct.fullBX - eventBX + 163 + 3 + 2;
        tmplct.remadeBX = ((tmplct.remadeBX % 3564) + 3564) % 3564;
        if (tmplct.remadeBX > 1782) tmplct.remadeBX -= 3564;
        tmplct.hasRemadeBX = true;
        if (doDebug > 0)
          cout << "remadeCLCTBX " << idLCT << " HS " << tmplct.keyStrip
               << " bx " << tmplct.BX << " fullBX " << tmplct.fullBX
               << " bunchCrossing " << eventBX << " remade "
               << tmplct.remadeBX << endl;
      }
      tmpidlcts.second.push_back(tmplct);

      if (doDebug > 2) cout << "fillCLCT " << idLCT << endl;
      if (doDebug > 2) {
        cout << "CLCT strip: " << tmplct.keyStrip;
        cout << " keyWG: " << tmplct.keyWG;
        cout << " pattern: " << tmplct.pattern;
        cout << " quality: " << tmplct.quality << endl;
      }
    }
    clct_container.push_back(tmpidlcts);
  }
}

void GifDisplay::fillCorrLCT(
    edm::Handle<CSCCorrelatedLCTDigiCollection> digicoll,
    vector<CSCIDLCTs>& lct_container) {
  for (CSCCorrelatedLCTDigiCollection::DigiRangeIterator j = digicoll->begin();
       j != digicoll->end(); j++) {
    const CSCCorrelatedLCTDigiCollection::Range& range = (*j).second;
    const CSCDetId& idLCT = (*j).first;

    CSCIDLCTs tmpidlcts;
    CSCDetID tmpID;

    tmpID.Endcap = idLCT.endcap();
    tmpID.Ring = idLCT.ring();  // ? 1 : id.ring();
    tmpID.Station = idLCT.station();
    tmpID.Chamber = idLCT.chamber();
    tmpID.Layer = idLCT.layer();

    tmpidlcts.first = tmpID;

    for (CSCCorrelatedLCTDigiCollection::const_iterator digiIt = range.first;
         digiIt != range.second; ++digiIt) {
      if (!digiIt->isValid()) continue;
      CorrelatedLCT tmplct;
      tmplct.keyWG = digiIt->getKeyWG();
      tmplct.keyStrip = digiIt->getStrip();
      tmplct.quality = digiIt->getQuality();
      tmplct.pattern = digiIt->getPattern();
      tmplct.BX = digiIt->getBX();
      tmplct.eighthStrip =
          (tmplct.keyStrip * 4 + digiIt->getQuartStripBit() * 2 +
           digiIt->getEighthStripBit());
      tmplct.slope = digiIt->getSlope();
      tmplct.bend = digiIt->getBend();
      tmpidlcts.second.push_back(tmplct);

      if (doDebug > 2) cout << "fillLCT " << idLCT << endl;
      if (doDebug > 2) {
        cout << "CorrelatedLCT strip: " << digiIt->getStrip();
        cout << " keyWG: " << digiIt->getKeyWG();
        cout << " pattern: " << digiIt->getPattern();
        cout << " quality: " << digiIt->getQuality() << endl;
      }
    }
    lct_container.push_back(tmpidlcts);
  }
}

void GifDisplay::fillGEMCluster(GEMPadDigiClusterCollection gemclusters,
                                vector<GEMCLUSTER>& gemcluster_container) {
  for (auto it = gemclusters.begin(); it != gemclusters.end(); ++it) {
    const GEMDetId id = (*it).first;
    const auto clvec = (*it).second;
    GEMDetID tmpID;

    tmpID.Endcap = id.region();
    tmpID.Ring = id.ring();  // ? 1 : id.ring();
    tmpID.Station = id.station();
    tmpID.Chamber = id.chamber();
    tmpID.Layer = id.layer();
    tmpID.Roll = id.roll();

    GEMCLUSTER tmpGEMCluster;
    tmpGEMCluster.first = tmpID;
    for (auto cluster = clvec.first; cluster != clvec.second; ++cluster) {
      if ((cluster->pads()).size() == 0) continue;
      GEMPadCluster tmpcluster;
      tmpcluster.firstPad = (cluster->pads()).at(0);
      tmpcluster.size = (cluster->pads()).size();
      tmpcluster.BX = cluster->bx();
      tmpGEMCluster.second.push_back(tmpcluster);
      if (doDebug > 1) cout << "fillGEMClusters " << id << endl;
      if (doDebug > 1) {
        cout << " firstPad " << tmpcluster.firstPad << " size "
             << tmpcluster.size << " BX " << tmpcluster.BX << endl;
      }
    }
    gemcluster_container.push_back(tmpGEMCluster);
  }
}

// ------------ method called once each job just before starting event loop
// ------------
void GifDisplay::beginJob() {}

// ------------ method called once each job just after ending the event loop
// ------------
void GifDisplay::endJob() {}

// ------------ method fills 'descriptions' with the allowed parameters for the
// module  ------------
void GifDisplay::fillDescriptions(
    edm::ConfigurationDescriptions& descriptions) {
  // The following says we do not know what parameters are allowed so do no
  // validation
  //  Please change this to state exactly what you do use, even if it is no
  //  parameters
  edm::ParameterSetDescription desc;
  desc.setUnknown();
  descriptions.addDefault(desc);
}

// define this as a plug-in
DEFINE_FWK_MODULE(GifDisplay);
