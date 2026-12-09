/**
* --------------------------------------------------------------------------------------------------------------------
* <copyright company="Aspose" file="TestAccessToken.cpp">
*  Copyright (c) 2026 Aspose.HTML for Cloud
* </copyright>
* <summary>
*  Permission is hereby granted, free of charge, to any person obtaining a copy
*  of this software and associated documentation files (the "Software"), to deal
*  in the Software without restriction, including without limitation the rights
*  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
*  copies of the Software, and to permit persons to whom the Software is
*  furnished to do so, subject to the following conditions:
*
*  The above copyright notice and this permission notice shall be included in all
*  copies or substantial portions of the Software.
*
*  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
*  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
*  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
*  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
*  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
*  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
*  SOFTWARE.
* </summary>
* --------------------------------------------------------------------------------------------------------------------
*/

#include "TestBase.h"

#include <stdexcept>
#include <string>

using namespace com::aspose::api;

class TestAccessToken : public TestBase
{
};

// Wrong credentials cannot pass on a retry: the constructor must fail at once
// with a clear message instead of sending requests without a token.
TEST_F(TestAccessToken, WrongCredentialsFailWithClearError)
{
	try
	{
		ApiConfiguration config(_XPLATSTR("wrong-client-id"), _XPLATSTR("wrong-client-secret"), basePath, authPath);
		FAIL() << "Expected std::runtime_error";
	}
	catch (const std::runtime_error& e)
	{
		const std::string message = e.what();
		EXPECT_NE(message.find("Check the client id and client secret"), std::string::npos) << message;
	}
}

// When the authorization server cannot be reached, every attempt is used
// and the error says so.
TEST_F(TestAccessToken, UnreachableServerFailsAfterRetries)
{
	try
	{
		ApiConfiguration config(clientId, clientSecret, basePath, _XPLATSTR("http://127.0.0.1:9/connect/token"));
		FAIL() << "Expected std::runtime_error";
	}
	catch (const std::runtime_error& e)
	{
		const std::string message = e.what();
		EXPECT_NE(message.find("after 3 attempts"), std::string::npos) << message;
	}
}

// The normal path still returns a working token.
TEST_F(TestAccessToken, ValidCredentialsGetToken)
{
	ApiConfiguration config(clientId, clientSecret, basePath, authPath);
	const utility::string_t header = config.getDefaultHeaders()[_XPLATSTR("Authorization")];
	EXPECT_GT(header.size(), std::string("Bearer ").size());
}
