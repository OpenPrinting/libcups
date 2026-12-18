//
// HTTP test program for CUPS.
//
// Copyright © 2021-2026 by OpenPrinting.
// Copyright © 2007-2018 by Apple Inc.
// Copyright © 1997-2006 by Easy Software Products.
//
// Licensed under Apache License v2.0.  See the file "LICENSE" for more
// information.
//
// Usage:
//
//   ./testhttp				Run unit tests
//   ./testhttp DNS-SD-FULLNAME		Resolve DNS-SD full name to URI
//   ./testhttp [-o FILENAME] URL	Get contents of URL
//   ./testhttp -d BASE64TEXT >TEXT	Decode test using Base64(URL)
//   ./testhttp -e TEXT >BASE64TEXT	Encode test using Base64
//   ./testhttp -E TEXT >BASE64URLTEXT	Encode test using Base64URL
//   ./testhttp -l HOSTNAME		Lookup hostname and show addresses
//   ./testhttp -u URI			Separate URI into components
//

#include "cups-private.h"
#include "test-internal.h"
#include <sys/stat.h>


//
// Types and structures...
//

typedef struct uri_test_s		// URI test cases
{
  http_uri_status_t	result;		// Expected return value
  const char		*uri,		// URI
			*scheme,	// Scheme string
			*username,	// Username:password string
			*hostname,	// Hostname string
			*resource;	// Resource string
  int			port,		// Port number
			assemble_port;	// Port number for httpAssembleURI()
  http_uri_coding_t	assemble_coding;// Coding for httpAssembleURI()
} uri_test_t;


//
// Local globals...
//

static uri_test_t	uri_tests[] =	// URI test data
			{
			  // Start with valid URIs
			  { HTTP_URI_STATUS_OK, "file:/filename",
			    "file", "", "", "/filename", 0, 0,
			    HTTP_URI_CODING_MOST },
			  { HTTP_URI_STATUS_OK, "file:/filename%20with%20spaces",
			    "file", "", "", "/filename with spaces", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "file:///filename",
			    "file", "", "", "/filename", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "file:///filename%20with%20spaces",
			    "file", "", "", "/filename with spaces", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "file://localhost/filename",
			    "file", "", "localhost", "/filename", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "file://localhost/filename%20with%20spaces",
			    "file", "", "localhost", "/filename with spaces", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://server/",
			    "http", "", "server", "/", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://username@server/",
			    "http", "username", "server", "/", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://username:passwor%64@server/",
			    "http", "username:password", "server", "/", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://username:passwor%64@server:8080/",
			    "http", "username:password", "server", "/", 8080, 8080,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://username:passwor%64@server:8080/directory/filename",
			    "http", "username:password", "server", "/directory/filename", 8080, 8080,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "http://[2000::10:100]:631/ipp",
			    "http", "", "2000::10:100", "/ipp", 631, 631,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "https://username:passwor%64@server/directory/filename",
			    "https", "username:password", "server", "/directory/filename", 443, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "ipp://username:passwor%64@[::1]/ipp",
			    "ipp", "username:password", "::1", "/ipp", 631, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "lpd://server/queue?reserve=yes",
			    "lpd", "", "server", "/queue?reserve=yes", 515, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "mailto:user@domain.com",
			    "mailto", "", "", "user@domain.com", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "socket://server/",
			    "socket", "", "server", "/", 9100, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "socket://192.168.1.1:9101/",
			    "socket", "", "192.168.1.1", "/", 9101, 9101,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "tel:8005551212",
			    "tel", "", "", "8005551212", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "ipp://username:password@[v1.fe80::200:1234:5678:9abc+eth0]:999/ipp",
			    "ipp", "username:password", "fe80::200:1234:5678:9abc%eth0", "/ipp", 999, 999,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "ipp://username:password@[fe80::200:1234:5678:9abc%25eth0]:999/ipp",
			    "ipp", "username:password", "fe80::200:1234:5678:9abc%eth0", "/ipp", 999, 999,
			    (http_uri_coding_t)(HTTP_URI_CODING_MOST | HTTP_URI_CODING_RFC6874) },
			  { HTTP_URI_STATUS_OK, "http://server/admin?DEVICE_URI=usb://HP/Photosmart%25202600%2520series?serial=MY53OK70V10400",
			    "http", "", "server", "/admin?DEVICE_URI=usb://HP/Photosmart%25202600%2520series?serial=MY53OK70V10400", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "lpd://Acme%20Laser%20(01%3A23%3A45).local._tcp._printer/",
			    "lpd", "", "Acme Laser (01:23:45).local._tcp._printer", "/", 515, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "ipp://HP%20Officejet%204500%20G510n-z%20%40%20Will's%20MacBook%20Pro%2015%22._ipp._tcp.local./",
			    "ipp", "", "HP Officejet 4500 G510n-z @ Will's MacBook Pro 15\"._ipp._tcp.local.", "/", 631, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_OK, "ipp://%22%23%2F%3A%3C%3E%3F%40%5B%5C%5D%5E%60%7B%7C%7D/",
			    "ipp", "", "\"#/:<>?@[\\]^`{|}", "/", 631, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_UNKNOWN_SCHEME, "smb://server/Some%20Printer",
			    "smb", "", "server", "/Some Printer", 0, 0,
			    HTTP_URI_CODING_ALL },

			  // Missing scheme
			  { HTTP_URI_STATUS_MISSING_SCHEME, "/path/to/file/index.html",
			    "file", "", "", "/path/to/file/index.html", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_MISSING_SCHEME, "//server/ipp",
			    "ipp", "", "server", "/ipp", 631, 0,
			    HTTP_URI_CODING_MOST  },

			  // Unknown scheme
			  { HTTP_URI_STATUS_UNKNOWN_SCHEME, "vendor://server/resource",
			    "vendor", "", "server", "/resource", 0, 0,
			    HTTP_URI_CODING_MOST  },

			  // Missing resource
			  { HTTP_URI_STATUS_MISSING_RESOURCE, "socket://[::192.168.2.1]",
			    "socket", "", "::192.168.2.1", "/", 9100, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_MISSING_RESOURCE, "socket://192.168.1.1:9101",
			    "socket", "", "192.168.1.1", "/", 9101, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_MISSING_RESOURCE, "https://printer.example.com?@evil.example.com/",
			    "https", "", "printer.example.com", "/?@evil.example.com/", 443, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad URI
			  { HTTP_URI_STATUS_BAD_URI, "",
			    "", "", "", "", 0, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad scheme
			  { HTTP_URI_STATUS_BAD_SCHEME, "://server/ipp",
			    "", "", "", "", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_SCHEME, "bad_scheme://server/resource",
			    "", "", "", "", 0, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad username
			  { HTTP_URI_STATUS_BAD_USERNAME, "http://username:passwor%6@server/resource",
			    "http", "", "", "", 80, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad hostname
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "http://[/::1]/index.html",
			    "http", "", "", "", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "http://[",
			    "http", "", "", "", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "http://serve%7/index.html",
			    "http", "", "", "", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "http://server with spaces/index.html",
			    "http", "", "", "", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "ipp://%2Fvar%2Frun%2Fserver.sock/ipp/print",
			    "ipp", "", "", "", 631, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "ipp://\"#/:<>?@[\\]^`{|}/",
			    "ipp", "", "", "", 631, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_HOSTNAME, "https://printer.example.com#@evil.example.com/",
			    "https", "", "", "", 443, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad port number
			  { HTTP_URI_STATUS_BAD_PORT, "http://127.0.0.1:9999a/index.html",
			    "http", "", "127.0.0.1", "", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_PORT, "http://127.0.0.1:4294967377/index.html",
			    "http", "", "127.0.0.1", "", 0, 0,
			    HTTP_URI_CODING_MOST  },

			  // Bad resource
			  { HTTP_URI_STATUS_BAD_RESOURCE, "mailto:\r\nbla",
			    "mailto", "", "", "", 0, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_RESOURCE, "http://server/index.html%",
			    "http", "", "server", "", 80, 0,
			    HTTP_URI_CODING_MOST  },
			  { HTTP_URI_STATUS_BAD_RESOURCE, "http://server/index with spaces.html",
			    "http", "", "server", "", 80, 0,
			    HTTP_URI_CODING_MOST  }
			};

static struct
{
  const char	*hostname,		// Hostname for httpAssembleURI()
		*uri;			// Expected URI
}			bracket_tests[] =// Bracketed host test data
			{
			  { "[2001:db8::31]", "ipp://[2001:db8::31]:8631/printers/test" },
			  { "[::1]", "ipp://[::1]:8631/printers/test" },
			  { "[fe80::1%25eth0]", "ipp://[fe80::1%25eth0]:8631/printers/test" },
			  { "[fe80::1%eth0]", "ipp://[fe80::1%25eth0]:8631/printers/test" },
			  { "[v1.fe80::1+eth0]", "ipp://[v1.fe80::1+eth0]:8631/printers/test" },
			  { "2001:db8::31", "ipp://[2001:db8::31]:8631/printers/test" },
			  { "[]", "ipp://%5B%5D:8631/printers/test" },
			  { "[2001:db8::31]/x", "ipp://%5B2001%3Adb8%3A%3A31%5D%2Fx:8631/printers/test" },
			  { "[2001:db8::31", "ipp://%5B2001%3Adb8%3A%3A31:8631/printers/test" }
			};

static const struct
{
  const char	*host;			// Hostname
  bool		numeric;		// Expected result
}			numeric_tests[] =
			{
			  { "127.0.0.1", true },
			  { "192.0.2.255", true },
			  { "0.0.0.0", true },
			  { "2001:db8::1", true },
			  { "[2001:db8::1]", true },
			  { "::ffff:192.0.2.1", true },
			  { "[fe80::1%eth0]", true },
			  { "fe80::1%25eth0", true },
			  { "printer.local", false },
			  { "123", false },
			  { "1.2.3", false },
			  { "1.2.3.4.5", false },
			  { "192.0.2.256", false },
			  { "1.2.3.4.", false },
			  { "1.2.3.4.example", false },
			  { "0001.2.3.4", false },
			  { "", false },
			  { "[2001:db8::1", false },
			  { "[]", false },
			  { "[printer.local]", false },
			  { "printer:local", false },
			  { "fe80::1%", false }
			};
static const char * const base64_tests[][2] =
			{
			  { "A", "QQ==" },
			  // 010000 01
			  { "AB", "QUI=" },
			  // 010000 010100 0010
			  { "ABC", "QUJD" },
			  // 010000 010100 001001 000011
			  { "ABCD", "QUJDRA==" },
			  // 010000 010100 001001 000011 010001 00
			  { "ABCDE", "QUJDREU=" },
			  // 010000 010100 001001 000011 010001 000100 0101
			  { "ABCDEF", "QUJDREVG" },
			  // 010000 010100 001001 000011 010001 000100 010101 000110
			};


//
// Local functions...
//

static bool	test_date(time_t t);
static bool	test_trace(void);
static void	trace_cb(http_t *http, bool outgoing, const char *data, size_t datalen, void *user_data);
static bool	trace_read_file(const char *filename, char *outdata, size_t *outlen, char *indata, size_t *inlen, int *records);


//
// 'main()' - Main entry.
//

int					// O - Exit status
main(int  argc,				// I - Number of command-line arguments
     char *argv[])			// I - Command-line arguments
{
  int		i, j, k;		// Looping vars
  http_t	*http;			// HTTP connection
  http_encryption_t encryption;		// Encryption type
  http_status_t	status;			// Status of GET command
  int		failures;		// Number of test failures
  char		buffer[8192];		// Input buffer
  long		bytes;			// Number of bytes read
  FILE		*out;			// Output file
  char		encode[256],		// Base64-encoded string
		decode[256];		// Base64-decoded string
  size_t	decodelen;		// Length of decoded string
  const char	*decodeptr;		// Pointer into Base64 string
  char		scheme[HTTP_MAX_URI],	// Scheme from URI
		hostname[HTTP_MAX_URI],	// Hostname from URI
		username[HTTP_MAX_URI],	// Username:password from URI
		resource[HTTP_MAX_URI];	// Resource from URI
  int		port;			// Port number from URI
  http_uri_status_t uri_status;		// Status of URI separation
  http_addrlist_t *addrlist,		// Address list
		*addr;			// Current address
  off_t		length, total;		// Length and total bytes
  time_t	start, current;		// Start and end time
  const char	*encoding;		// Negotiated Content-Encoding
  static const char * const uri_status_strings[] =
  {					// URI encode/decode status strings
    "HTTP_URI_STATUS_OVERFLOW",
    "HTTP_URI_STATUS_BAD_ARGUMENTS",
    "HTTP_URI_STATUS_BAD_RESOURCE",
    "HTTP_URI_STATUS_BAD_PORT",
    "HTTP_URI_STATUS_BAD_HOSTNAME",
    "HTTP_URI_STATUS_BAD_USERNAME",
    "HTTP_URI_STATUS_BAD_SCHEME",
    "HTTP_URI_STATUS_BAD_URI",
    "HTTP_URI_STATUS_OK",
    "HTTP_URI_STATUS_MISSING_SCHEME",
    "HTTP_URI_STATUS_UNKNOWN_SCHEME",
    "HTTP_URI_STATUS_MISSING_RESOURCE"
  };


  // Do API tests if we don't have a URL on the command-line...
  if (argc == 1)
  {
    failures = 0;

    // httpGetDateString()/httpGetDateTime()
    if (!test_date(0))
      failures ++;
    if (!test_date(time(NULL)))
      failures ++;
    if (!test_date(INT_MAX))
      failures ++;
    if (!test_date(UINT_MAX))
      failures ++;

    // httpDecode64()/httpEncode64()
    testBegin("httpDecode64()/httpEncode64()");

    for (i = 0, j = 0; i < (int)(sizeof(base64_tests) / sizeof(base64_tests[0])); i ++)
    {
      httpEncode64(encode, sizeof(encode), base64_tests[i][0], strlen(base64_tests[i][0]), false);
      decodelen = sizeof(decode);
      httpDecode64(decode, &decodelen, base64_tests[i][1], &decodeptr);

      if (strcmp(decode, base64_tests[i][0]))
      {
        failures ++;

        if (j)
	{
	  testEnd(false);
	  j = 1;
	}

        testError("httpDecode64() returned \"%s\", expected \"%s\".", decode, base64_tests[i][0]);
      }
      else if (*decodeptr)
      {
        failures ++;

        if (j)
        {
          testEnd(false);
          j = 1;
	}

        testError("httpDecode64() returned \"%s\", expected end of string.", decodeptr);
      }

      if (strcmp(encode, base64_tests[i][1]))
      {
        failures ++;

        if (j)
	{
	  testEnd(false);
	  j = 1;
	}

        testError("httpEncode64() returned \"%s\", expected \"%s\".", encode, base64_tests[i][1]);
      }
    }

    if (!j)
      testEnd(true);

    // httpGetHostname()
    testBegin("httpGetHostname()");

    if (httpGetHostname(NULL, hostname, sizeof(hostname)))
      testEndMessage(true, "%s", hostname);
    else
    {
      failures ++;
      testEnd(false);
    }

    // httpAddrGetList()
    testBegin("httpAddrGetList(%s)", hostname);

    addrlist = httpAddrGetList(hostname, AF_UNSPEC, NULL);
    if (addrlist)
    {
      for (i = 0, addr = addrlist; addr; i ++, addr = addr->next)
      {
        char	numeric[1024];		// Numeric IP address


	httpAddrGetString(&(addr->addr), numeric, sizeof(numeric));
	if (!strcmp(numeric, "UNKNOWN"))
	  break;
      }

      if (addr)
        testEndMessage(false, "bad address for %s", hostname);
      else
        testEndMessage(true, "%d address(es) for %s", i, hostname);

      httpAddrFreeList(addrlist);
    }
    else if (_cups_isdigit(hostname[0]))
    {
      testEndMessage(true, "ignored because hostname is numeric");
    }
    else if (!strncmp(hostname, "mac-", 4) && _cups_isdigit(hostname[4]))
    {
      testEndMessage(true, "ignored because GitHub Actions macOS runner doesn't resolve its own hostname");
    }
    else
    {
      failures ++;
      testEnd(false);
    }

    // Test _httpIsNumericHost()...
    testBegin("_httpIsNumericHost()");
    for (i = 0, j = 0; i < (int)(sizeof(numeric_tests) / sizeof(numeric_tests[0])); i ++)
    {
      if (_httpIsNumericHost(numeric_tests[i].host) != numeric_tests[i].numeric)
      {
        if (!j)
          testEnd(false);
        j ++;
        testError("    \"%s\": got %s, expected %s", numeric_tests[i].host, numeric_tests[i].numeric ? "false" : "true", numeric_tests[i].numeric ? "true" : "false");
      }
    }
    if (!j)
      testEnd(true);
    else
      failures ++;

    // Test httpSeparateURI()...
    testBegin("httpSeparateURI()");
    for (i = 0, j = 0; i < (int)(sizeof(uri_tests) / sizeof(uri_tests[0])); i ++)
    {
      uri_status = httpSeparateURI(HTTP_URI_CODING_MOST, uri_tests[i].uri, scheme, sizeof(scheme), username, sizeof(username), hostname, sizeof(hostname), &port, resource, sizeof(resource));
      if (uri_status != uri_tests[i].result || strcmp(scheme, uri_tests[i].scheme) || strcmp(username, uri_tests[i].username) || strcmp(hostname, uri_tests[i].hostname) || port != uri_tests[i].port || strcmp(resource, uri_tests[i].resource))
      {
        failures ++;

	if (!j)
	{
	  testEnd(false);
	  j = 1;
	}

        testError("\"%s\":", uri_tests[i].uri);

	if (uri_status != uri_tests[i].result)
	  testError("    Returned %s instead of %s", uri_status_strings[uri_status + 8], uri_status_strings[uri_tests[i].result + 8]);

        if (strcmp(scheme, uri_tests[i].scheme))
	  testError("    Scheme \"%s\" instead of \"%s\"", scheme, uri_tests[i].scheme);

	if (strcmp(username, uri_tests[i].username))
	  testError("    Username \"%s\" instead of \"%s\"", username, uri_tests[i].username);

	if (strcmp(hostname, uri_tests[i].hostname))
	  testError("    Hostname \"%s\" instead of \"%s\"", hostname, uri_tests[i].hostname);

	if (port != uri_tests[i].port)
	  testError("    Port %d instead of %d", port, uri_tests[i].port);

	if (strcmp(resource, uri_tests[i].resource))
	  testError("    Resource \"%s\" instead of \"%s\"", resource, uri_tests[i].resource);
      }
    }

    if (!j)
      testEndMessage(true, "%d URIs tested", (int)(sizeof(uri_tests) / sizeof(uri_tests[0])));

    // Test httpAssembleURI()...
    testBegin("httpAssembleURI()");
    for (i = 0, j = 0, k = 0; i < (int)(sizeof(uri_tests) / sizeof(uri_tests[0])); i ++)
    {
      if (uri_tests[i].result == HTTP_URI_STATUS_OK && !strstr(uri_tests[i].uri, "%64") && strstr(uri_tests[i].uri, "//"))
      {
        k ++;
	uri_status = httpAssembleURI(uri_tests[i].assemble_coding, buffer, sizeof(buffer), uri_tests[i].scheme, uri_tests[i].username, uri_tests[i].hostname, uri_tests[i].assemble_port, uri_tests[i].resource);

        if (uri_status != HTTP_URI_STATUS_OK)
	{
          failures ++;

	  if (!j)
	  {
	    testEnd(false);
	    j = 1;
	  }

          testError("\"%s\": %s", uri_tests[i].uri, uri_status_strings[uri_status + 8]);
        }
	else if (strcmp(buffer, uri_tests[i].uri))
	{
          failures ++;

	  if (!j)
	  {
	    testEnd(false);
	    j = 1;
	  }

          testError("\"%s\": assembled = \"%s\"", uri_tests[i].uri, buffer);
	}
      }
    }

    if (!j)
      testEndMessage(true, "%d URIs tested", k);

    // Test httpAssembleURI() with hostnames that are already in URI form...
    testBegin("httpAssembleURI(bracketed host)");
    for (i = 0, j = 0; i < (int)(sizeof(bracket_tests) / sizeof(bracket_tests[0])); i ++)
    {
      uri_status = httpAssembleURIf(HTTP_URI_CODING_ALL, buffer, sizeof(buffer), "ipp", NULL, bracket_tests[i].hostname, 8631, "/printers/%s", "test");

      if (uri_status != HTTP_URI_STATUS_OK || strcmp(buffer, bracket_tests[i].uri))
      {
        failures ++;

        if (!j)
        {
          testEnd(false);
          j = 1;
        }

        testError("\"%s\": %s, assembled = \"%s\"", bracket_tests[i].hostname, uri_status_strings[uri_status + 8], buffer);
      }
    }

    if (!j)
      testEndMessage(true, "%d hostnames tested", (int)(sizeof(bracket_tests) / sizeof(bracket_tests[0])));

    // httpAssembleUUID
    testBegin("httpAssembleUUID");
    httpAssembleUUID("hostname.example.com", 631, "printer", 12345, buffer, sizeof(buffer));
    if (strncmp(buffer, "urn:uuid:", 9))
    {
      testEndMessage(false, "%s", buffer);
      failures ++;
    }
    else
      testEndMessage(true, "%s", buffer);

    // httpSetTraceCallback/File
    if (!test_trace())
      failures ++;

    // httpConnectURI
    testBegin("httpConnectURI(\"ipp://127.0.0.1:631/ipp/print\", require_ca=true)");
    if ((http = httpConnectURI("ipp://127.0.0.1:631/ipp/print", hostname, sizeof(hostname), &port, resource, sizeof(resource), /*blocking*/true, /*msec*/0, /*cancel*/NULL, /*require_ca*/true)) != NULL)
    {
      testEndMessage(false, "got connection without encryption");
      httpClose(http);
      failures ++;
    }
    else
      testEnd(true);

    return (failures);
  }
  else if (strstr(argv[1], "._tcp"))
  {
    // Test resolving an mDNS name.
    char	resolved[1024];		// Resolved URI

    testBegin("httpResolveURI(%s, HTTP_RESOLVE_DEFAULT)", argv[1]);

    if (!httpResolveURI(argv[1], resolved, sizeof(resolved), HTTP_RESOLVE_DEFAULT, NULL, NULL))
    {
      testEnd(false);
      return (1);
    }
    else
      testEndMessage(true, "%s", resolved);

    testBegin("httpResolveURI(%s, HTTP_RESOLVE_FQDN)", argv[1]);

    if (!httpResolveURI(argv[1], resolved, sizeof(resolved), HTTP_RESOLVE_FQDN, NULL, NULL))
    {
      testEnd(false);
      return (1);
    }
    else if (strstr(resolved, ".local:"))
    {
      testEndMessage(false, "%s", resolved);
      return (1);
    }
    else
    {
      testEndMessage(true, "%s", resolved);
      return (0);
    }
  }
  else if (!strcmp(argv[1], "-d") && argc == 3)
  {
    // Test httpDecode64
    size_t	bufsize = sizeof(buffer);
					// Output size

    if (httpDecode64(buffer, &bufsize, argv[2], NULL))
    {
      fwrite(buffer, 1, bufsize, stdout);
      return (0);
    }

    return (1);
  }
  else if (!strcmp(argv[1], "-e") && argc == 3)
  {
    // Test httpEncode64 for Base64
    if (httpEncode64(buffer, sizeof(buffer), argv[2], strlen(argv[2]), false))
    {
      puts(buffer);
      return (0);
    }

    return (1);
  }
  else if (!strcmp(argv[1], "-E") && argc == 3)
  {
    // Test httpEncode64 for Base64url
    if (httpEncode64(buffer, sizeof(buffer), argv[2], strlen(argv[2]), true))
    {
      puts(buffer);
      return (0);
    }

    return (1);
  }
  else if (!strcmp(argv[1], "-l") && argc == 3)
  {
    // Test address lookup...
    if ((addrlist = httpAddrGetList(argv[2], AF_UNSPEC, NULL)) != NULL)
    {
      printf("%s:\n", argv[2]);

      for (i = 0, addr = addrlist; addr; i ++, addr = addr->next)
      {
        char	numeric[1024];		// Numeric IP address

        printf("    %s\n", httpAddrGetString(&(addr->addr), numeric, sizeof(numeric)));
      }

      httpAddrFreeList(addrlist);
      return (0);
    }
    else
    {
      printf("%s: %s\n", argv[2], cupsGetErrorString());
      return (1);
    }
  }
  else if (!strcmp(argv[1], "-u") && argc == 3)
  {
    // Test URI separation...
    uri_status = httpSeparateURI(HTTP_URI_CODING_ALL, argv[2], scheme, sizeof(scheme), username, sizeof(username), hostname, sizeof(hostname), &port, resource, sizeof(resource));
    printf("uri_status = %s\n", uri_status_strings[uri_status + 8]);
    printf("scheme     = \"%s\"\n", scheme);
    printf("username   = \"%s\"\n", username);
    printf("hostname   = \"%s\"\n", hostname);
    printf("port       = %d\n", port);
    printf("resource   = \"%s\"\n", resource);

    return (0);
  }

  // Test HTTP GET requests...
  http = NULL;
  out  = stdout;

  for (i = 1; i < argc; i ++)
  {
    int new_auth;

    if (!strcmp(argv[i], "-o"))
    {
      i ++;
      if (i >= argc)
        break;

      if ((out = fopen(argv[i], "wb")) == NULL)
      {
        perror(argv[i]);
        return (1);
      }

      continue;
    }

    httpSeparateURI(HTTP_URI_CODING_MOST, argv[i], scheme, sizeof(scheme),
                    username, sizeof(username),
                    hostname, sizeof(hostname), &port,
		    resource, sizeof(resource));

    if (!_cups_strcasecmp(scheme, "https") || !_cups_strcasecmp(scheme, "ipps") ||
        port == 443)
      encryption = HTTP_ENCRYPTION_ALWAYS;
    else
      encryption = HTTP_ENCRYPTION_IF_REQUESTED;

    http = httpConnect(hostname, port, NULL, AF_UNSPEC, encryption, 1, 30000, NULL);
    if (http == NULL)
    {
      perror(hostname);
      continue;
    }

    if (httpIsEncrypted(http))
    {
      char *creds;
      char info[1024], expstr[256];
      static const char *trusts[] = { "OK", "Invalid", "Changed", "Expired", "Renewed", "Unknown" };
      if ((creds = httpCopyPeerCredentials(http)) != NULL)
      {
	char *lcreds;
        http_trust_t trust = cupsGetCredentialsTrust(NULL, hostname, creds, /*require_ca*/true);

        cupsGetCredentialsInfo(creds, info, sizeof(info));

//	printf("Count: %u\n", (unsigned)cupsArrayGetCount(creds));
        printf("Trust: %s (%s)\n", trusts[trust], cupsGetErrorString());
        printf("Expiration: %s\n", httpGetDateString(cupsGetCredentialsExpiration(creds), expstr, sizeof(expstr)));
        printf("IsValidName: %s\n", cupsAreCredentialsValidForName(hostname, creds) ? "true" : "false");
        printf("String: \"%s\"\n", info);

	printf("LoadCredentials: %s\n", (lcreds = cupsCopyCredentials(NULL, hostname)) != NULL ? "true" : "false");
	cupsGetCredentialsInfo(lcreds, info, sizeof(info));
//	printf("    Count: %u\n", (unsigned)cupsArrayGetCount(lcreds));
	printf("    String: \"%s\"\n", info);

#if 0
        if (lcreds && cupsArrayGetCount(creds) == cupsArrayGetCount(lcreds))
        {
          http_credential_t	*cred, *lcred;

          for (i = 1, cred = (http_credential_t *)cupsArrayGetFirst(creds), lcred = (http_credential_t *)cupsArrayGetFirst(lcreds);
               cred && lcred;
               i ++, cred = (http_credential_t *)cupsArrayGetNext(creds), lcred = (http_credential_t *)cupsArrayGetNext(lcreds))
          {
            if (cred->datalen != lcred->datalen)
              printf("    Credential #%d: Different lengths (saved=%d, current=%d)\n", i, (int)cred->datalen, (int)lcred->datalen);
            else if (memcmp(cred->data, lcred->data, cred->datalen))
              printf("    Credential #%d: Different data\n", i);
            else
              printf("    Credential #%d: Matches\n", i);
          }
        }
#endif // 0

        if (trust != HTTP_TRUST_OK)
	{
	  printf("SaveCredentials: %s\n", cupsSaveCredentials(NULL, hostname, creds, /*key*/NULL) ? "true" : "false");
	  trust = cupsGetCredentialsTrust(NULL, hostname, creds, /*require_ca*/false);
	  printf("New Trust: %s\n", trusts[trust]);
 	  printf("SaveCredentials (NULL): %s\n", cupsSaveCredentials(NULL, hostname, /*creds*/NULL, /*key*/NULL) ? "true" : "false");
	}

        free(creds);
        free(lcreds);
      }
      else
      {
        puts("No credentials!");
      }
    }

    printf("Checking file \"%s\"...\n", resource);

    new_auth = 0;

    do
    {
      if (!_cups_strcasecmp(httpGetField(http, HTTP_FIELD_CONNECTION), "close"))
      {
	httpClearFields(http);
	if (!httpConnectAgain(http, 30000, NULL))
	{
          status = HTTP_STATUS_ERROR;
          break;
	}
      }

      if (http->authstring && !strncmp(http->authstring, "Digest ", 7) && !new_auth)
        _httpSetDigestAuthString(http, http->nextnonce, "HEAD", resource);

      httpClearFields(http);
      httpSetField(http, HTTP_FIELD_AUTHORIZATION, httpGetAuthString(http));
      httpSetField(http, HTTP_FIELD_ACCEPT_LANGUAGE, "en");

      if (!httpWriteRequest(http, "HEAD", resource))
      {
        if (httpConnectAgain(http, 30000, NULL))
        {
          status = HTTP_STATUS_UNAUTHORIZED;
          continue;
        }
        else
        {
          status = HTTP_STATUS_ERROR;
          break;
        }
      }

      while ((status = httpUpdate(http)) == HTTP_STATUS_CONTINUE);

      new_auth = 0;

      if (status == HTTP_STATUS_UNAUTHORIZED)
      {
        // Flush any error message...
	httpFlush(http);

        // See if we can do authentication...
        new_auth = 1;

	if (!cupsDoAuthentication(http, "HEAD", resource))
	{
	  status = HTTP_STATUS_CUPS_AUTHORIZATION_CANCELED;
	  break;
	}

	if (!httpConnectAgain(http, 30000, NULL))
	{
	  status = HTTP_STATUS_ERROR;
	  break;
	}

	continue;
      }
      else if (status == HTTP_STATUS_UPGRADE_REQUIRED)
      {
	// Flush any error message...
	httpFlush(http);

	// Reconnect...
	if (!httpConnectAgain(http, 30000, NULL))
	{
	  status = HTTP_STATUS_ERROR;
	  break;
	}

	// Upgrade with encryption...
	httpSetEncryption(http, HTTP_ENCRYPTION_REQUIRED);

	// Try again, this time with encryption enabled...
	continue;
      }
    }
    while (status == HTTP_STATUS_UNAUTHORIZED ||
           status == HTTP_STATUS_UPGRADE_REQUIRED);

    if (status == HTTP_STATUS_OK)
      puts("HEAD OK:");
    else
      printf("HEAD failed with status %d...\n", status);

    encoding = httpGetContentEncoding(http);

    printf("Requesting file \"%s\" (Accept-Encoding: %s)...\n", resource,
           encoding ? encoding : "identity");

    new_auth = 0;

    do
    {
      if (!_cups_strcasecmp(httpGetField(http, HTTP_FIELD_CONNECTION), "close"))
      {
	httpClearFields(http);
	if (!httpConnectAgain(http, 30000, NULL))
	{
          status = HTTP_STATUS_ERROR;
          break;
	}
      }

      if (http->authstring && !strncmp(http->authstring, "Digest ", 7) && !new_auth)
        _httpSetDigestAuthString(http, http->nextnonce, "GET", resource);

      httpClearFields(http);
      httpSetField(http, HTTP_FIELD_AUTHORIZATION, httpGetAuthString(http));
      httpSetField(http, HTTP_FIELD_ACCEPT_LANGUAGE, "en");
      httpSetField(http, HTTP_FIELD_ACCEPT_ENCODING, encoding);

      if (!httpWriteRequest(http, "GET", resource))
      {
        if (httpConnectAgain(http, 30000, NULL))
        {
          status = HTTP_STATUS_UNAUTHORIZED;
          continue;
        }
        else
        {
          status = HTTP_STATUS_ERROR;
          break;
        }
      }

      while ((status = httpUpdate(http)) == HTTP_STATUS_CONTINUE);

      new_auth = 0;

      if (status == HTTP_STATUS_UNAUTHORIZED)
      {
        // Flush any error message...
	httpFlush(http);

        // See if we can do authentication...
        new_auth = 1;

	if (!cupsDoAuthentication(http, "GET", resource))
	{
	  status = HTTP_STATUS_CUPS_AUTHORIZATION_CANCELED;
	  break;
	}

	if (!httpConnectAgain(http, 30000, NULL))
	{
	  status = HTTP_STATUS_ERROR;
	  break;
	}

	continue;
      }
      else if (status == HTTP_STATUS_UPGRADE_REQUIRED)
      {
	// Flush any error message...
	httpFlush(http);

	// Reconnect...
	if (!httpConnectAgain(http, 30000, NULL))
	{
	  status = HTTP_STATUS_ERROR;
	  break;
	}

	// Upgrade with encryption...
	httpSetEncryption(http, HTTP_ENCRYPTION_REQUIRED);

	// Try again, this time with encryption enabled...
	continue;
      }
    }
    while (status == HTTP_STATUS_UNAUTHORIZED || status == HTTP_STATUS_UPGRADE_REQUIRED);

    if (status == HTTP_STATUS_OK)
      puts("GET OK:");
    else
      printf("GET failed with status %d...\n", status);

    start  = time(NULL);
    length = httpGetLength(http);
    total  = 0;

    while ((bytes = httpRead(http, buffer, sizeof(buffer))) > 0)
    {
      total += bytes;
      fwrite(buffer, (size_t)bytes, 1, out);
      if (out != stdout)
      {
        current = time(NULL);
        if (current == start)
          current ++;

        printf("\r" CUPS_LLFMT "/" CUPS_LLFMT " bytes ("
	       CUPS_LLFMT " bytes/sec)      ", CUPS_LLCAST total,
	       CUPS_LLCAST length, CUPS_LLCAST (total / (current - start)));
        fflush(stdout);
      }
    }
  }

  if (out != stdout)
    putchar('\n');

  puts("Closing connection to server...");
  httpClose(http);

  if (out != stdout)
    fclose(out);

  return (0);
}


//
// 'test_date()' - Test the date/time functions for a specific time.
//

static bool				// O - `true` on success, `false` on failure
test_date(time_t t)			// I - Time in seconds since Jan 1, 1970
{
  char		dateval[256];		// Date string
  time_t	timeval;		// Time value


  testBegin("httpGetDateString(%lu)", (unsigned long)t);
  if (httpGetDateString(t, dateval, sizeof(dateval)))
  {
    testEndMessage(true, dateval);
  }
  else
  {
    testEnd(false);
    return (false);
  }

  testBegin("httpGetDateTime(\"%s\")", dateval);
  if ((unsigned long)(timeval = httpGetDateTime(dateval)) == (unsigned long)t)
  {
    testEnd(true);
    return (true);
  }
  else
  {
    testEndMessage(false, "got %lu, expected %lu", (unsigned long)timeval, (unsigned long)t);
    return (false);
  }
}


//
// Trace test data...
//

typedef struct trace_data_s		// Trace callback data
{
  char		outdata[32768],		// Outgoing data
		indata[32768];		// Incoming data
  size_t	outlen,			// Length of outgoing data
		inlen;			// Length of incoming data
  bool		overflow;		// Did a buffer overflow?
} trace_data_t;


//
// 'test_trace()' - Test httpSetTraceCallback and httpSetTraceFile.
//
// This test connects to a listening socket on the loopback interface, traces
// the client connection to a file and the server connection to a callback, and
// then compares the traced data with the data that was actually sent.
//

static bool				// O - `true` on success, `false` on failure
test_trace(void)
{
  bool		ret = false;		// Return value
  int		lfd = -1;		// Listening socket
  http_addr_t	addr;			// Listen address
  socklen_t	addrlen;		// Length of address
  int		port;			// Listening port
  http_t	*client = NULL,		// Client connection
		*server = NULL;		// Server connection
  cups_file_t	*fp;			// Temporary file
  char		filename[1024],		// Trace filename
		line[1024],		// Line from connection
		*sent = NULL,		// Data the client sent
		*traced = NULL;		// Data traced to the file
  size_t	sentlen = 0,		// Length of data sent
		tracedlen,		// Length of traced outgoing data
		tinlen;			// Length of traced incoming data
  char		tin[256];		// Traced incoming data
  int		i,			// Looping var
		records;		// Number of records in the trace file
  trace_data_t	*data = NULL;		// Server trace data
  struct stat	fileinfo;		// Trace file information
  off_t		filesize;		// Size of trace file
  static const char *response = "HTTP/1.1 200 OK\r\n";
					// Server response line


  testBegin("httpSetTraceCallback/File");

  // Create an empty trace file...
  if ((fp = cupsCreateTempFile("testhttp", ".txt", filename, sizeof(filename))) == NULL)
  {
    testEndMessage(false, "cupsCreateTempFile: %s", cupsGetErrorString());
    return (false);
  }
  cupsFileClose(fp);

  // Bad filenames must fail...
  if (httpSetTraceFile(NULL, filename))
  {
    testEndMessage(false, "httpSetTraceFile(NULL, ...) returned true");
    goto done;
  }

  // Listen on an ephemeral loopback port...
  memset(&addr, 0, sizeof(addr));
  addr.ipv4.sin_family      = AF_INET;
  addr.ipv4.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

  if ((lfd = httpAddrListen(&addr, 0)) < 0)
  {
    testEndMessage(false, "httpAddrListen: %s", cupsGetErrorString());
    goto done;
  }

  addrlen = sizeof(addr);
  if (getsockname(lfd, (struct sockaddr *)&addr, &addrlen))
  {
    testEndMessage(false, "getsockname: %s", strerror(errno));
    goto done;
  }

  port = httpAddrGetPort(&addr);

  // Connect and accept...
  if ((client = httpConnect("127.0.0.1", port, /*addrlist*/NULL, AF_INET, HTTP_ENCRYPTION_NEVER, /*blocking*/true, /*msec*/30000, /*cancel*/NULL)) == NULL)
  {
    testEndMessage(false, "httpConnect(127.0.0.1:%d): %s", port, cupsGetErrorString());
    goto done;
  }

  if ((server = httpAcceptConnection(lfd, /*blocking*/true)) == NULL)
  {
    testEndMessage(false, "httpAcceptConnection: %s", cupsGetErrorString());
    goto done;
  }

  if (httpSetTraceFile(client, "/nonexistent-dir/trace.txt"))
  {
    testEndMessage(false, "httpSetTraceFile(\"/nonexistent-dir/trace.txt\") returned true");
    goto done;
  }

  if (!httpSetTraceFile(client, filename))
  {
    testEndMessage(false, "httpSetTraceFile(\"%s\"): %s", filename, strerror(errno));
    goto done;
  }

  if ((data = calloc(1, sizeof(trace_data_t))) == NULL || (sent = malloc(32768)) == NULL || (traced = malloc(32768)) == NULL)
  {
    testEndMessage(false, "Unable to allocate memory.");
    goto done;
  }

  httpSetTraceCallback(server, trace_cb, data);

  // Send a request line and 19800 bytes of text, which are written with a
  // single flush and must be split into two records in the trace file...
  sentlen = (size_t)snprintf(sent, 32768, "GET /trace HTTP/1.1\r\n");

  for (i = 0; i < 200; i ++)
    sentlen += (size_t)snprintf(sent + sentlen, 32768 - sentlen, "%097d\r\n", i);

  if (httpPrintf(client, "GET /trace HTTP/1.1\r\n") < 0 || httpPrintf(client, "%s", sent + 21) < 0 || httpFlushWrite(client) < 0)
  {
    testEndMessage(false, "httpPrintf(client): %s", strerror(httpGetError(client)));
    goto done;
  }

  // Read everything on the server side and send a response...
  for (i = 0; i < 201; i ++)
  {
    if (!httpGets(server, line, sizeof(line)))
    {
      testEndMessage(false, "httpGets(server) failed on line %d: %s", i + 1, strerror(httpGetError(server)));
      goto done;
    }
  }

  if (httpPrintf(server, "%s", response) < 0 || httpFlushWrite(server) < 0)
  {
    testEndMessage(false, "httpPrintf(server): %s", strerror(httpGetError(server)));
    goto done;
  }

  if (!httpGets(client, line, sizeof(line)) || strcmp(line, "HTTP/1.1 200 OK"))
  {
    testEndMessage(false, "httpGets(client) got \"%s\"", line);
    goto done;
  }

  // Stop tracing, then send some more data that must not be in the file...
  if (!httpSetTraceFile(client, NULL))
  {
    testEndMessage(false, "httpSetTraceFile(NULL) returned false");
    goto done;
  }

  if (stat(filename, &fileinfo))
  {
    testEndMessage(false, "stat(\"%s\"): %s", filename, strerror(errno));
    goto done;
  }

  filesize = fileinfo.st_size;

  httpPrintf(client, "NOT TRACED\r\n");
  httpFlushWrite(client);
  httpGets(server, line, sizeof(line));

  if (stat(filename, &fileinfo) || fileinfo.st_size != filesize)
  {
    testEndMessage(false, "trace file changed after httpSetTraceFile(NULL)");
    goto done;
  }

  // Check the server callback data...
  if (data->overflow)
  {
    testEndMessage(false, "too much data traced by callback");
    goto done;
  }
  else if (data->inlen != (sentlen + 12) || memcmp(data->indata, sent, sentlen) || memcmp(data->indata + sentlen, "NOT TRACED\r\n", 12))
  {
    testEndMessage(false, "callback got %u incoming bytes, expected %u", (unsigned)data->inlen, (unsigned)(sentlen + 12));
    goto done;
  }
  else if (data->outlen != strlen(response) || memcmp(data->outdata, response, data->outlen))
  {
    testEndMessage(false, "callback got %u outgoing bytes, expected %u", (unsigned)data->outlen, (unsigned)strlen(response));
    goto done;
  }

  // Check the trace file...
  tracedlen = 32768;
  tinlen    = sizeof(tin);

  if (!trace_read_file(filename, traced, &tracedlen, tin, &tinlen, &records))
  {
    testEndMessage(false, "unable to parse trace file \"%s\"", filename);
    goto done;
  }
  else if (tracedlen != sentlen || memcmp(traced, sent, sentlen))
  {
    testEndMessage(false, "trace file has %u outgoing bytes, expected %u", (unsigned)tracedlen, (unsigned)sentlen);
    goto done;
  }
  else if (tinlen != strlen(response) || memcmp(tin, response, tinlen))
  {
    testEndMessage(false, "trace file has %u incoming bytes, expected %u", (unsigned)tinlen, (unsigned)strlen(response));
    goto done;
  }
  else if (records < 3)
  {
    // At least 2 for the 19821 bytes that were sent (records are limited to
    // 16k) and 1 for the response...
    testEndMessage(false, "trace file has %d records, expected at least 3", records);
    goto done;
  }

  testEndMessage(true, "%u bytes out, %u bytes in, %d records", (unsigned)tracedlen, (unsigned)tinlen, records);
  ret = true;

  done:

  httpClose(client);
  httpClose(server);

  if (lfd >= 0)
    httpAddrClose(NULL, lfd);

  unlink(filename);
  free(data);
  free(sent);
  free(traced);

  return (ret);
}


//
// 'trace_cb()' - Save traced data.
//

static void
trace_cb(http_t     *http,		// I - HTTP connection
         bool       outgoing,		// I - `true` if sent, `false` if received
         const char *data,		// I - Data
         size_t     datalen,		// I - Length of data
         void       *user_data)		// I - Trace data
{
  trace_data_t	*td = (trace_data_t *)user_data;
					// Trace data
  char		*buffer = outgoing ? td->outdata : td->indata;
					// Buffer
  size_t	*len = outgoing ? &td->outlen : &td->inlen;
					// Length of data in buffer


  (void)http;

  if ((*len + datalen) > sizeof(td->outdata))
  {
    td->overflow = true;
    return;
  }

  memcpy(buffer + *len, data, datalen);
  *len += datalen;
}


//
// 'trace_read_file()' - Read the data in a trace file.
//
// Each record starts with "O" or "I" and a timestamp, followed by hex dump lines
// whose offsets start at 0 and must not exceed 16k.
//

static bool				// O - `true` on success, `false` on error
trace_read_file(const char *filename,	// I  - Trace filename
                char       *outdata,	// I  - Outgoing data buffer
                size_t     *outlen,	// IO - Size of buffer/length of outgoing data
                char       *indata,	// I  - Incoming data buffer
                size_t     *inlen,	// IO - Size of buffer/length of incoming data
                int        *records)	// O  - Number of records
{
  cups_file_t	*fp;			// Trace file
  char		line[1024],		// Line from file
		*ptr,			// Pointer into line
		*buffer = NULL;		// Current buffer
  size_t	bufsize = 0,		// Size of current buffer
		*buflen = NULL,		// Length of data in current buffer
		outsize = *outlen,	// Size of outgoing buffer
		insize = *inlen;	// Size of incoming buffer
  unsigned	offset,			// Offset of hex dump line
		expected = 0,		// Expected offset
		byte;			// Byte value
  int		i,			// Looping var
		count;			// Number of characters scanned
  bool		ret = true;		// Return value


  *outlen  = 0;
  *inlen   = 0;
  *records = 0;

  if ((fp = cupsFileOpen(filename, "r")) == NULL)
    return (false);

  while (ret && cupsFileGets(fp, line, sizeof(line)))
  {
    if (!line[0])
    {
      continue;
    }
    else if ((line[0] == 'O' || line[0] == 'I') && line[1] == ' ')
    {
      // Start of record...
      if (line[0] == 'O')
      {
        buffer  = outdata;
        bufsize = outsize;
        buflen  = outlen;
      }
      else
      {
        buffer  = indata;
        bufsize = insize;
        buflen  = inlen;
      }

      expected = 0;
      (*records) ++;
    }
    else if (!buffer || sscanf(line, "%6x%n", &offset, &count) != 1 || offset != expected || offset >= 16384)
    {
      // Bad hex dump line...
      ret = false;
    }
    else
    {
      // Hex bytes, up to the "|" that starts the text...
      for (i = 0, ptr = line + count; i < 16 && *ptr == ' ' && ptr[1] != ' '; i ++)
      {
        if (sscanf(ptr, " %2x", &byte) != 1 || *buflen >= bufsize)
        {
          ret = false;
          break;
        }

        buffer[(*buflen) ++] = (char)byte;
        ptr += 3;
      }

      expected += 16;
    }
  }

  cupsFileClose(fp);

  return (ret);
}
