#include "gtest/gtest.h"

#include "EvolutionStruct.hxx"

#include <TFile.h>
#include <TTree.h>

#include <cstdio>
#include <memory>
#include <vector>

struct FileGuard {
  std::string fileName;
  ~FileGuard() {
    std::remove(fileName.c_str());
  }
};

TEST(TTree, RenameSplitCollection)
{
   constexpr auto fileName{"test_ttree_rename_split_collection.root"};
   FileGuard _{fileName};

   {
      auto file = std::unique_ptr<TFile>(TFile::Open(fileName, "RECREATE"));
      TTree tree = TTree("t", "");

      auto vec = new std::vector<EvolutionStruct_V2>({EvolutionStruct_V2{1.0}});
      tree.Branch("vec", "std::vector<EvolutionStruct_V2>", &vec, 32000, 99);

      tree.Fill();
      tree.Write();

      file->Close();
   }

   auto file = std::unique_ptr<TFile>(TFile::Open(fileName));
   auto tree = file->Get<TTree>("t");

   std::vector<EvolutionStruct_V3> *vec = nullptr;
   tree->SetBranchAddress("vec", &vec);

   tree->GetEntry(0);
   ASSERT_EQ(1u, vec->size());
   EXPECT_FLOAT_EQ(1.0, vec->at(0).fNewMember);
}

TEST(TTree, EvolveStdMapValue)
{
   constexpr auto fileName{"test_ttree_evolve_std_map_value.root"};
   FileGuard _{fileName};

   {
      auto file = std::unique_ptr<TFile>(TFile::Open(fileName, "RECREATE"));
      TTree tree = TTree("t", "");

      auto map = new std::map<int, EvolutionStruct_V2>{};
      (*map)[42] = EvolutionStruct_V2{2.0};
      tree.Branch("map", "std::map<int, EvolutionStruct_V2>", &map, 32000, 99);

      tree.Fill();
      tree.Write();

      file->Close();
   }

   auto file = std::unique_ptr<TFile>(TFile::Open(fileName));
   auto tree = file->Get<TTree>("t");

   std::map<int, EvolutionStruct_V3> map;
   tree->GetBranch("map")->SetObject(&map);

   tree->GetEntry(0);
   ASSERT_EQ(1u, map.size());
   EXPECT_FLOAT_EQ(2.0, map.at(42).fNewMember);
}
