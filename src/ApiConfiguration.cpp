/**
* --------------------------------------------------------------------------------------------------------------------
* <copyright company="Aspose" file="ApiConfiguration.cpp">
*  Copyright (c) 2022 Aspose.HTML for Cloud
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


#include "ApiConfiguration.h"
#include "OAuth2Token.h"

#include <chrono>
#include <stdexcept>
#include <string>
#include <thread>


namespace com {
namespace aspose {
namespace api {

namespace {

const int TokenAttempts = 3;

// Network errors (no status), 5xx, 429 and a 200 answer without a readable token
// can pass on their own (the server is briefly unavailable or throttles many
// clients that start at once), so they are retried.
bool is_retryable_status(int status)
{
	return status == 0 || status == 200 || status == 429 || status >= 500;
}

// Gets an access token, retrying temporary failures; throws std::runtime_error
// when no token could be obtained.
utility::string_t get_access_token(const utility::string_t& authPath, const utility::string_t& clientId, const utility::string_t& clientSecret)
{
	const std::string authUrl = utility::conversions::to_utf8string(authPath);
	std::string lastError;

	for (int attempt = 1; attempt <= TokenAttempts; ++attempt)
	{
		OAuth2Token oauth;
		std::string error;
		try
		{
			oauth.request_token(authPath, clientId, clientSecret).wait();
		}
		catch (const std::exception& e)
		{
			error = e.what();
		}

		const utility::string_t token = oauth.get_acc_token();
		if (!token.empty())
		{
			return token;
		}

		const int status = oauth.get_status_code();
		if (!is_retryable_status(status))
		{
			throw std::runtime_error("Could not get an access token from " + authUrl + ": HTTP "
				+ std::to_string(status) + ". Check the client id and client secret.");
		}
		if (status != 0 && status != 200)
		{
			error = "HTTP " + std::to_string(status);
		}
		else if (error.empty())
		{
			error = status == 200 ? "the answer has no access_token" : "no answer";
		}
		lastError = error;

		if (attempt < TokenAttempts)
		{
			std::this_thread::sleep_for(std::chrono::seconds(attempt));
		}
	}

	throw std::runtime_error("Could not get an access token from " + authUrl + " after "
		+ std::to_string(TokenAttempts) + " attempts: " + lastError);
}

}

ApiConfiguration::ApiConfiguration(	const utility::string_t& clientId, const utility::string_t& clientSecret, const utility::string_t& basePath, const utility::string_t& authPath)
	: m_BaseUrl(basePath)
{
	const utility::string_t acc_token = get_access_token(authPath, clientId, clientSecret);

	//Set as default header
	setDefaultHeader(web::http::header_names::authorization, _XPLATSTR("Bearer ") + acc_token);
}

ApiConfiguration::~ApiConfiguration()
{
}

web::http::client::http_client_config& ApiConfiguration::getHttpConfig()
{
    return m_HttpConfig;
}

void ApiConfiguration::setHttpConfig( web::http::client::http_client_config& value )
{
    m_HttpConfig = value;
}

utility::string_t ApiConfiguration::getBaseUrl() const
{
    return m_BaseUrl;
}

void ApiConfiguration::setBaseUrl( const utility::string_t value )
{
    m_BaseUrl = value;
}

utility::string_t ApiConfiguration::getUserAgent() const
{
    return m_UserAgent;
}

void ApiConfiguration::setUserAgent( const utility::string_t value )
{
    m_UserAgent = value;
}

std::map<utility::string_t, utility::string_t>& ApiConfiguration::getDefaultHeaders()
{
    return m_DefaultHeaders;
}

void ApiConfiguration::setDefaultHeader(const utility::string_t key, const utility::string_t value)
{
	m_DefaultHeaders[key] = value;
}

utility::string_t ApiConfiguration::getApiKey( const utility::string_t& prefix) const
{
    auto result = m_ApiKeys.find(prefix);
    if( result != m_ApiKeys.end() )
    {
        return result->second;
    }
    return utility::conversions::to_string_t("");
}

void ApiConfiguration::setApiKey( const utility::string_t& prefix, const utility::string_t& apiKey )
{
    m_ApiKeys[prefix] = apiKey;
}

}
}
}
