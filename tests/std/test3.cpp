//===---------------------------------------------------------------------===//
//	Copyright 2025 Leaning Technologies
//===---------------------------------------------------------------------===//

// RUN: %compile -o %t.js %s 2>%t.log && %run | %FileCheck --check-prefixes=CHECK,CHECK_%target %s


#include <tests.h>
#include <string>

void webMain()
{
	std::string str;
	assertPrint("String empty construction 1/2:", str.size());
	// CHECK: String empty construction 1/2: 0
	assertPrint("String empty construction 2/2:", str.capacity());
	// There is no short string in genericjs: nothing is allocated for an empty
	// string and the first allocation is 16 bytes, 1 is for the terminator
	// CHECK_js: String empty construction 2/2: 0
	// The short string is used in linear memory: the object is 12 bytes, 1 is
	// for the size and 1 for the terminator
	// CHECK_wasm: String empty construction 2/2: 10
	// CHECK_asmjs: String empty construction 2/2: 10
	std::string str2("test");
	assertPrint("String construction 1/2:", str2.size());
	// CHECK: String construction 1/2: 4
	assertPrint("String construction 2/2:", str2.capacity());
	// CHECK_js: String construction 2/2: 15
	// CHECK_wasm: String construction 2/2: 10
	// CHECK_asmjs: String construction 2/2: 10
	str2.insert(0, "pre", 3);
	assertPrint("String insertion 1/2:", str2.c_str());
	// CHECK: String insertion 1/2: pretest
	str2.insert(0, str2.data()+3, 4);
	assertPrint("String insertion 2/2:", str2.c_str());
	// CHECK: String insertion 2/2: testpretest
	std::string a("BBBBB-CCC-");
	a.append("AAAAAA",6);
	assertPrint("String concatenation:", a.c_str());
	// CHECK: String concatenation: BBBBB-CCC-AAAAAA
}
