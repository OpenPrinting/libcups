//
// JWT API unit tests for CUPS.
//
// Copyright © 2023-2025 by OpenPrinting.
//
// Licensed under Apache License v2.0.  See the file "LICENSE" for more
// information.
//

#include "cups.h"
#include "jwt.h"
#include "test-internal.h"


//
// 'main()' - Main entry.
//

int					// O - Exit status
main(int  argc,				// I - Number of command-line arguments
     char *argv[])			// I - Command-line arguments
{
  int		i;			// Looping var
  cups_jwt_t	*jwt;			// JSON Web Token object
  cups_json_t	*jwk;			// JSON Web Key Set
  char		*s;			// Temporary string


  if (argc == 1)
  {
    // Do unit tests...
    cups_json_t	*pubjwk;		// Public key set
    char	*temp;			// Temporary string
    static const char * const examples[][2] =
    {					// JWT examples
      {
        "eyJ0eXAiOiJKV1QiLA0KICJhbGciOiJIUzI1NiJ9."
	    "eyJpc3MiOiJqb2UiLA0KICJleHAiOjEzMDA4MTkzODAsDQo"
	    "gImh0dHA6Ly9leGFtcGxlLmNvbS9pc19yb290Ijp0cnVlfQ."
	    "dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk",
	"{\"kty\":\"oct\","
	    "\"k\":\"AyM1SysPpbyDfgZld3umj1qzKObwVMkoqQ-EstJQLr_T-1qS0gZH75"
	    "aKtMN3Yj0iPS4hcgUuTwjAzZr1Z9CAow\"}"
      },
      {
        "eyJhbGciOiJSUzI1NiJ9."
            "eyJpc3MiOiJqb2UiLA0KICJleHAiOjEzMDA4MTkzODAsDQogImh0dHA6Ly9leGFt"
            "cGxlLmNvbS9pc19yb290Ijp0cnVlfQ."
            "cC4hiUPoj9Eetdgtv3hF80EGrhuB__dzERat0XF9g2VtQgr9PJbu3XOiZj5RZmh7"
            "AAuHIm4Bh-0Qc_lF5YKt_O8W2Fp5jujGbds9uJdbF9CUAr7t1dnZcAcQjbKBYNX4"
            "BAynRFdiuB--f_nZLgrnbyTyWzO75vRK5h6xBArLIARNPvkSjtQBMHlb1L07Qe7K"
            "0GarZRmB_eSN9383LcOLn6_dO--xi12jzDwusC-eOkHWEsqtFZESc6BfI7noOPqv"
            "hJ1phCnvWh6IeYI2w9QOYEUipUTI8np6LbgGY9Fs98rqVt5AXLIhWkWywlVmtVrB"
            "p0igcN_IoypGlUPQGe77Rw",
	"{\"kty\":\"RSA\","
            "\"n\":\"ofgWCuLjybRlzo0tZWJjNiuSfb4p4fAkd_wWJcyQoTbji9k0l8W26mPddx"
            "HmfHQp-Vaw-4qPCJrcS2mJPMEzP1Pt0Bm4d4QlL-yRT-SFd2lZS-pCgNMs"
            "D1W_YpRPEwOWvG6b32690r2jZ47soMZo9wGzjb_7OMg0LOL-bSf63kpaSH"
            "SXndS5z5rexMdbBYUsLA9e-KXBdQOS-UTo7WTBEMa2R2CapHg665xsmtdV"
            "MTBQY4uDZlxvb3qCo5ZwKh9kG4LT6_I5IhlJH7aGhyxXFvUK-DWNmoudF8"
            "NAco9_h9iaGNj8q2ethFkMLs91kzk2PAcDTW9gb54h4FRWyuXpoQ\","
            "\"e\":\"AQAB\","
            "\"d\":\"Eq5xpGnNCivDflJsRQBXHx1hdR1k6Ulwe2JZD50LpXyWPEAeP88vLNO97I"
            "jlA7_GQ5sLKMgvfTeXZx9SE-7YwVol2NXOoAJe46sui395IW_GO-pWJ1O0"
            "BkTGoVEn2bKVRUCgu-GjBVaYLU6f3l9kJfFNS3E0QbVdxzubSu3Mkqzjkn"
            "439X0M_V51gfpRLI9JYanrC4D4qAdGcopV_0ZHHzQlBjudU2QvXt4ehNYT"
            "CBr6XCLQUShb1juUO1ZdiYoFaFQT5Tw8bGUl_x_jTj3ccPDVZFD9pIuhLh"
            "BOneufuBiB4cS98l2SR_RQyGWSeWjnczT0QU91p1DhOVRuOopznQ\","
            "\"p\":\"4BzEEOtIpmVdVEZNCqS7baC4crd0pqnRH_5IB3jw3bcxGn6QLvnEtfdUdi"
            "YrqBdss1l58BQ3KhooKeQTa9AB0Hw_Py5PJdTJNPY8cQn7ouZ2KKDcmnPG"
            "BY5t7yLc1QlQ5xHdwW1VhvKn-nXqhJTBgIPgtldC-KDV5z-y2XDwGUc\","
            "\"q\":\"uQPEfgmVtjL0Uyyx88GZFF1fOunH3-7cepKmtH4pxhtCoHqpWmT8YAmZxa"
            "ewHgHAjLYsp1ZSe7zFYHj7C6ul7TjeLQeZD_YwD66t62wDmpe_HlB-TnBA"
            "-njbglfIsRLtXlnDzQkv5dTltRJ11BKBBypeeF6689rjcJIDEz9RWdc\","
            "\"dp\":\"BwKfV3Akq5_MFZDFZCnW-wzl-CCo83WoZvnLQwCTeDv8uzluRSnm71I3Q"
            "CLdhrqE2e9YkxvuxdBfpT_PI7Yz-FOKnu1R6HsJeDCjn12Sk3vmAktV2zb"
            "34MCdy7cpdTh_YVr7tss2u6vneTwrA86rZtu5Mbr1C1XsmvkxHQAdYo0\","
            "\"dq\":\"h_96-mK1R_7glhsum81dZxjTnYynPbZpHziZjeeHcXYsXaaMwkOlODsWa"
            "7I9xXDoRwbKgB719rrmI2oKr6N3Do9U0ajaHF-NKJnwgjMd2w9cjz3_-ky"
            "NlxAr2v4IKhGNpmM5iIgOS1VZnOZ68m6_pbLBSp3nssTdlqvd0tIiTHU\","
            "\"qi\":\"IYd7DHOhrWvxkwPQsRM2tOgrjbcrfvtQJipd-DlcxyVuuM9sQLdgjVk2o"
            "y26F0EmpScGLq2MowX7fhd_QJQ3ydy5cY7YIBi87w93IKLEdfnbJtoOPLU"
            "W0ITrJReOgo1cq9SbsxYawBgfp_gh6A5603k2-ZQwVK0JKSHuLFkuQ3U\""
            "}"
      },
      // P-256 example uses wrong curve...
      /*{
        "eyJhbGciOiJFUzI1NiJ9."
            "eyJpc3MiOiJqb2UiLA0KICJleHAiOjEzMDA4MTkzODAsDQogImh0dHA6Ly9leGFt"
            "cGxlLmNvbS9pc19yb290Ijp0cnVlfQ."
            "DtEhU3ljbEg8L38VWAfUAqOyKAM6-Xx-F4GawxaepmXFCgfTjDxw5djxLa8ISlSA"
            "pmWQxfKTUJqPP3-Kg6NU1Q",
	"{\"kty\":\"EC\","
            "\"crv\":\"P-256\","
            "\"x\":\"f83OJ3D2xF1Bg8vub9tLe1gHMzV76e8Tus9uPHvRVEU\","
            "\"y\":\"x_FEzRu9m36HLN_tue659LNpXW6pCyStikYjKIWI5a0\","
            "\"d\":\"jpsQnnGQmL-YBIffH1136cspYG6-0iY7X1fCE9-E9LI\""
            "}"
      }*/
    };
    static const char * const mldsa_jwt =
					// ML-DSA-44 JWT signed with the RFC 9964 example key
            "eyJhbGciOiJNTC1EU0EtNDQiLCJraWQiOiJUNHhsNzBTN01UNlplcTZyOVY5ZlBK"
            "R1ZuNzZ3Zm5YSjIxLWd5bzBHdTZvIn0.eyJpc3MiOiJqb2UiLCJleHAiOjEzMDA4"
            "MTkzODAsImh0dHA6Ly9leGFtcGxlLmNvbS9pc19yb290Ijp0cnVlfQ.sBib-SyHT"
            "3sAJCGVZiO3KwYGxvK52JgxeZl3jYtZDLKECnG3efH447VNZuY89VmU3VFvs_mK8"
            "FytfAf3njoS1vWMpgz6Eea5ZcH1g4QtxrrPAa7UFMAQsOShYgKKPsMY1I3OpZ5vn"
            "jbw1itLUxXC4DNHN6beM-yMY0umzXHe8WhP64a_oodomwt3rE4IC8B2Kga5VCpB-"
            "9pH7WabFzyUaXN0HUociV4kUFc1CcF0TiZwggGuoJZ8CpaR2eOpFmsxJFQh5FKh3"
            "jYYaX_9Lex_MKDqDFPZc-KMBB9d_QNjW3DbR0QLjH-yKA3_R6U5q9bz2rwEB51X3"
            "emwy1H-m8-pBB470qWGH241YF6LJG1z4NORRbmWuSYJMkrIR_TB6VH6qgcMJ9fMH"
            "aQ03p_h-ZnFIGc3QQZ6V_bV2sQ5Tlef7TtR5QzIsgYA70iRCwpCpdnG0XCeIJAOn"
            "47zLWPWjlxMfIRpvnHtVFLOwnNbdJervbiVM7jFvVG5Mfle3ZJI9aqvJhhSZGwAt"
            "MBjsFybnwQQfGiQ8uFpCub95nxIaM8vPfCzUFmRpiIqKAHxwe1N7qwR1E5oKj_k_"
            "wKsmWck3fFKCKGZhfZQOh5lhc7pt-66dlhyN2P9KyqAliAWnbLGyQbMWbpkjJ8J4"
            "4f9llln7d0hOyKnJt6GRHb2Pn1aUZd1p9YYrIVT1Lv9POigQAHrhJ6iudmF3l6_e"
            "kF6lC3OTRB-AVNeU4nPZFzp1Ys_MvSxTZiLveuBgomoxLPA1PWJdiKV_TCRnmPSQ"
            "cfSeivNX5jARb5SIq4SEkax908_QELp1EZy31m-aXlQR-KQpc7stFb4f49elQjfX"
            "6WB4UbvghdYrWrwxdbhI9iAulCIaFbGbUZoF5Pz7uLWRpCXjtmoK5Xx1_GKLqb75"
            "kv9GWHBjK3iKMwmc3YujQQa-prJgh77H1M7TVl_iGmyP-6833EfPYeHbRl9ecyfW"
            "xbdw_U9J8DPeCo3LLqhMRCLQByv4ptURtREUzrXpbCidx12tSVBIrYC--JR_Dk5N"
            "FcIK8W1i7ynSkWqNryU96U6RPul2iFJw7GZlTyXCjlp78VffcK82SLEbbHtnZXq4"
            "JLoyAG_CdzADmZVWCnFqgd_G6TQ8mdsg66XpEzMZB5JyV1y9f0RPmsFsBpmCIPrz"
            "1Jkql8j0Gg79Ue0nQ8rE25IGjsEtBIXVxHRYep-Eh-TDRiksqodkx4NFm3tSL2F1"
            "yUV6N4V4d1k0Lny7cem0oJ5VbLCq4TZsJLiShgn3WrYVzuK_9uWmddyWtWqB8ds8"
            "0rvUT-xBGNMJNR-BrkT-IOEnmyij6xWLk-LyY8WIeesKdBr1_VA_TZ9SuQHIaeVT"
            "a7R30O7fF4O8kgmplgi8a0oSTLfDwx_L8sC0Oirxt8MU4B6USns-6_yzMy4CdqCS"
            "P7Rn3NwfVrFYhR_RYX9EBebtzCu8Yl3jAxFEO1GJvmZ2R_oHFB6mSEu0J7TO4jdj"
            "6dxyc4uTGAxMXE6b6-JJ_89v3oC4ytemazmp-0mXi-2dQiVVrMMphkdsC6ygh7Ik"
            "XfOtJDxJ1Ns2aa9ui6IMOdgreJA17ygQa25hfukkvjtr5Rs9qr8H_TvcRXuMTg3D"
            "0MDJffevbOX9lfVyx3GyJDemUmvLFfYVEHlHY3VhSd5bHxJozsJUY_MODyl9zjdO"
            "Vb_GJ3KsJRNb-IvjJkG5OSmte_LN7wIrp_ZvQ3fZygttflCLgterbW7-Nb7dFgN7"
            "Y8eEZq2fQYNJJ2s8D-KOXQbNARVH49qCZ-0stSW504mdI5_UWgc8Ir1fQHqR3dBN"
            "1KdKbqyfG142u1HGTDOTYKLrhdYP15VyneT3fw9mcpPK_UFDTyXHimv_Wr43KOr8"
            "2g7bAeV-IULKE72ZpTJyY6Kisz9KT_Fp-gKYXomxijKU0OxJx5PBde_lt8Qqkg3L"
            "gdS3vH9kEPJ9aaB6xG9CD3N2ipVDNdUbdkHstEISPzV8gRsFwKDDt9M6-eVHSdB8"
            "rO15WKXuyx_IiAVzbU6ULJtlh5YZx_XtOzjxSScvTEY33mFF1r0KC95JP4eJRMJb"
            "_8F4oYKsdYboN-RY_5fJna0QRpG1_0vC4s2gKt3tBlOoydfrLZdxCeF2hrH3l-dk"
            "_cTg22UOziEy57TdImolJ3pWClQzLyaT46xj6LHsk53c2_xaBoahVHYuYpI6_e9u"
            "ylhpSO2Vz-9Fj0wFgSeLe4u9-gvzQrb2yS-oaoWG26D5WkzIiDOkSFFAv3lKYGkM"
            "rdzKDhOHpccLxtgIV_KN3VC8wz9FUUbbscSdl2hIrAWxWUII6DRyYjoruG8B-U1U"
            "X-_kFLGTgdqrpONdfB4RuLpx9oU64oj7O5SuENa7-1xnUtoWlgXK7RqUTSleg4Hc"
            "5OBQalAAxtToy1oBk579WDZVGBcgQWgm5AZO_Op2fpZlbGonYijRLN-4_a6XfWUM"
            "QndjdMT063SvzZ3gNNeLjMQ6uqp5uHMEByekswZrppSGsfzcjd973JsW9mupbIMZ"
            "6MpStk3_mvY5HO25TFObDGI-guogx5qBHWtDVzqnLHRKneem7YTVo4UbeVO8nQEy"
            "CtWktMhvEMocky1eK3wHRj4rYVPIkESA7YiNxouPakyA2kjaA55mpLADBo5t-If5"
            "e1OaoTQF3H5Yz3gY_chGqgVo05atdK-7YtzBZsU_8yltibcw_wcwUWA8GW5y24B6"
            "_qNGNzfBa2IZi6XPyAqwVQS63ksGMKskMG7pdZWH780QkjZUnLBuGkQtE4gMrPhG"
            "MfquMtAeGT_LDjStZG-O5KXuHte6zwEVX-W8B7RvGco7xdRhGWTp6AG2OAWBX6sV"
            "yHTt43_9eLDOEP9LuBVdZtuU_69oeTnPtqjs9s95JYY9UQu7SXdKdPgUKHmaFQBv"
            "_bzYkrwJCmCYKKRnNJCQZ5KHV6VEh2fwQ_dm_2kM81DGH34i9sPQGmfERnK1zlzx"
            "2QQWwvnYP-r9wQ-SxS-gCuRgy36dvaY9wg5dwCtJfQBk3zinZonmFYaQCaFTl0IJ"
            "uXr_EC8P4uHw2ylo045x5p3-trS_1VPsbvJA0m6vzzbEITKpJuyr3ONOGpgMSAPH"
            "Zbwp6_XN4sdJgITc09aRF6tb5sAJxIAXlVwoqOv0vUFJDI2Q1RqmMfS7fAFEhZ6g"
            "Z-rweoDDBUhOGd2gIGOoaLY9QAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
            "AAAAAAAAAAAAAYSGyk";
    static const char * const mldsa_jwk =
					// ML-DSA-44 public key from RFC 9964 appendix A.1
            "{\"kty\":\"AKP\","
            "\"alg\":\"ML-DSA-44\","
            "\"pub\":\""
            "unH59k4RuutY-pxvu24U5h8YZD2rSVtHU5qRZsoBmBMcRPgmu9VuNOVdteXi1zNI"
            "XjnqJg_GAAxepLqA00Vc3lO0bzRIKu39VFD8Lhuk8l0V-cFEJC-zm7UihxiQMMUE"
            "mOFxe3x1ixkKZ0jqmqP3rKryx8tSbtcXyfea64QhT6XNje2SoMP6FViBDxLHBQo2"
            "dwjRls0k5a-XSQSu2OTOiHLoaWsLe8pQ5FLNfTDqmkrawDEdZyxr3oSWJAsHQxRj"
            "cIiVzZuvwxYy1zl2STiP2vy_fTBaPemkleynQzqPg7oPCyXEE8bjnJbrfWkbNNN8"
            "438e6tHPIX4l7zTuzz98YPhLjt_d6EBdT4MldsYe-Y4KLyjaGHcAlTkk9oa5RhRw"
            "W89T0z_t1DSO3dvfKLUGXh8gd1BD6Fz5MfgpF5NjoafnQEqDjsAAhrCXY4b-Y3yY"
            "JEdX4_dp3dRGdHG_rWcPmgX4JG7lCnser4f8QGnDriqiAzJYEXeS8LzUngg_0bx0"
            "lqv_KcyU5IaLISFO0xZSU5mmEPvdSoDnyAcV8pV44qhLtAvd29n0ehG259oRihtl"
            "jTWeiu9V60a1N2tbZVl5mEqSK-6_xZvNYA1TCdzNctvweH24unV7U3wer9XA9Q6k"
            "vJWDVJ4oKaQsKMrCSMlteBJMRxWbGK7ddUq6F7GdQw-3j2M-qdJvVKm9UPjY9rc1"
            "lPgol25-oJxTu7nxGlbJUH-4m5pevAN6NyZ6lfhbjWTKlxkrEKZvQXs_Yf6cpXEw"
            "pI_ZJeriq1UC1XHIpRkDwdOY9MH3an4RdDl2r9vGl_IwlKPNdh_5aF3jLgn7PCit"
            "1FNJAwC8fIncAXgAlgcXIpRXdfJk4bBiO89GGccSyDh2EgXYdpG3XvNgGWy7npuS"
            "oNTE7WIyblAk13UQuO4sdCbMIuriCdyfE73mvwj15xgb07RZRQtFGlFTmnFcIdZ9"
            "0zDrWXDbANntv7KCKwNvoTuv64bY3HiGbj-NQ-U9eMylWVpvr4hrXcES8c9K3PqH"
            "WADZC0iIOvlzFv4VBoc_wVflcOrL_SIoaNFCNBAZZq-2v5lAgpJTqVOtqJ_HVrao"
            "SfcKy5g45p-qULunXj6Jwq21fobQiKubBKKOZwcJFyJD7F4ACKXOrz-HIvSHMCWW"
            "_9dVrRuCpJw0s0aVFbRqopDNhu446nqb4_EDYQM1tTHMozPd_jKxRRD0sH75X8Zo"
            "ToxFSpLBDbtdWcenxj-zBf6IGWfZnmaetjKEBYJWC7QDQx1A91pJVJCEgieCkoIf"
            "TqkeQuePpIyu48g2FG3P1zjRF-kumhUTfSjo5qS0YiZQy0E1BMs6M11EvuxXRsHC"
            "lLHoy5nLYI2Sj4zjVjYyxSHyPRPGGo9hwB34yWxzYNtPPGiqXS_dNCpi_zRZwRY4"
            "lCGrQ-hYTEWIK1Dm5OlttvC4_eiQ1dv63NiGkLRJ5kJA3bICN0fzCDY-MBqnd1cW"
            "n8YVBijVkgtaoascjL9EywDgJdeHnXK0eeOvUxHHhXJVkNqcibn8O4RQdpVU60TS"
            "A-uiu675ytIjcBHC6kTv8A8pmkj_4oypPd-F92YIJC741swkYQoeIHj8rE-ThcMU"
            "kF7KqC5VORbZTRp8HsZSqgiJcIPaouuxd1-8Rxrid3fXkE6p8bkrysPYoxWEJgh7"
            "ZFsRCPDWX-yTeJwFN0PKFP1j0F6YtlLfK5wv-c4F8ZQHA_-yc_gODicy7KmWDZgb"
            "TP07e7gEWzw4MFRrndjbDQ"
            "\"}";
    static const cups_jwa_t mldsa_algs[] =
    {					// ML-DSA algorithms
      CUPS_JWA_ML_DSA_44,
      CUPS_JWA_ML_DSA_65,
      CUPS_JWA_ML_DSA_87
    };
    static const char * const mldsa_names[] =
    {					// ML-DSA algorithm names
      "ML-DSA-44",
      "ML-DSA-65",
      "ML-DSA-87"
    };


    testBegin("cupsJWTNew(NULL, NULL)");
    jwt = cupsJWTNew(NULL, NULL);
    testEnd(jwt != NULL);

    testBegin("cupsJWTSetClaimNumber(CUPS_JWT_IAT)");
    cupsJWTSetClaimNumber(jwt, CUPS_JWT_IAT, (double)time(NULL) + 86400.0);
    testEnd(cupsJWTGetClaimNumber(jwt, CUPS_JWT_IAT) > 0.0);

    testBegin("cupsJWTSetClaimString(CUPS_JWT_SUB)");
    cupsJWTSetClaimString(jwt, CUPS_JWT_SUB, "joe.user");
    testEnd(cupsJWTGetClaimString(jwt, CUPS_JWT_SUB) != NULL);

    testBegin("cupsJWTMakePrivateKey(HS256)");
    jwk = cupsJWTMakePrivateKey(CUPS_JWA_HS256);
    testEnd(jwk != NULL);

    if ((temp = cupsJSONExportString(jwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTSign(HS256)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_HS256, jwk));

    testBegin("cupsJWTHasValidSignature(HS256)");
    testEnd(cupsJWTHasValidSignature(jwt, jwk));

    cupsJSONDelete(jwk);

    testBegin("cupsJWTMakePrivateKey(RS256)");
    jwk = cupsJWTMakePrivateKey(CUPS_JWA_RS256);
    testEnd(jwk != NULL);

    if ((temp = cupsJSONExportString(jwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTMakePublicKey(RS256)");
    pubjwk = cupsJWTMakePublicKey(jwk);
    testEnd(pubjwk != NULL);

    if ((temp = cupsJSONExportString(pubjwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTSign(RS256)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_RS256, jwk));

    testBegin("cupsJWTHasValidSignature(RS256)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    testBegin("cupsJWTSign(RS384)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_RS384, jwk));

    testBegin("cupsJWTHasValidSignature(RS384)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    testBegin("cupsJWTSign(RS512)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_RS512, jwk));

    testBegin("cupsJWTHasValidSignature(RS512)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    cupsJSONDelete(jwk);
    cupsJSONDelete(pubjwk);

    testBegin("cupsJWTMakePrivateKey(ES256)");
    jwk = cupsJWTMakePrivateKey(CUPS_JWA_ES256);
    testEnd(jwk != NULL);

    if ((temp = cupsJSONExportString(jwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTMakePublicKey(ES256)");
    pubjwk = cupsJWTMakePublicKey(jwk);
    testEnd(pubjwk != NULL);

    if ((temp = cupsJSONExportString(pubjwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTSign(ES256)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_ES256, jwk));

    testBegin("cupsJWTHasValidSignature(ES256)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    cupsJSONDelete(jwk);
    cupsJSONDelete(pubjwk);

    testBegin("cupsJWTMakePrivateKey(ES384)");
    jwk = cupsJWTMakePrivateKey(CUPS_JWA_ES384);
    testEnd(jwk != NULL);

    if ((temp = cupsJSONExportString(jwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTMakePublicKey(ES384)");
    pubjwk = cupsJWTMakePublicKey(jwk);
    testEnd(pubjwk != NULL);

    if ((temp = cupsJSONExportString(pubjwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTSign(ES384)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_ES384, jwk));

    testBegin("cupsJWTHasValidSignature(ES384)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    cupsJSONDelete(jwk);
    cupsJSONDelete(pubjwk);

    testBegin("cupsJWTMakePrivateKey(ES512)");
    jwk = cupsJWTMakePrivateKey(CUPS_JWA_ES512);
    testEnd(jwk != NULL);

    if ((temp = cupsJSONExportString(jwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTMakePublicKey(ES512)");
    pubjwk = cupsJWTMakePublicKey(jwk);
    testEnd(pubjwk != NULL);

    if ((temp = cupsJSONExportString(pubjwk)) != NULL)
    {
      puts(temp);
      free(temp);
    }

    testBegin("cupsJWTSign(ES512)");
    testEnd(cupsJWTSign(jwt, CUPS_JWA_ES512, jwk));

    testBegin("cupsJWTHasValidSignature(ES512)");
    testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

    cupsJSONDelete(jwk);
    cupsJSONDelete(pubjwk);

    for (i = 0; i < (int)(sizeof(mldsa_algs) / sizeof(mldsa_algs[0])); i ++)
    {
      testBegin("cupsJWTMakePrivateKey(%s)", mldsa_names[i]);
      if ((jwk = cupsJWTMakePrivateKey(mldsa_algs[i])) == NULL)
      {
        // Older TLS libraries don't support ML-DSA...
        if (cupsGetErrorString() && strstr(cupsGetErrorString(), "not supported"))
	  testEndMessage(true, "skipped, %s", cupsGetErrorString());
	else
	  testEndMessage(false, "%s", cupsGetErrorString());
	continue;
      }
      testEnd(true);

      testBegin("cupsJWTMakePublicKey(%s)", mldsa_names[i]);
      pubjwk = cupsJWTMakePublicKey(jwk);
      testEnd(pubjwk != NULL && cupsJSONFind(pubjwk, "pub") != NULL && cupsJSONFind(pubjwk, "priv") == NULL);

      testBegin("cupsJWTSign(%s)", mldsa_names[i]);
      testEnd(cupsJWTSign(jwt, mldsa_algs[i], jwk));

      testBegin("cupsJWTHasValidSignature(%s)", mldsa_names[i]);
      testEnd(cupsJWTHasValidSignature(jwt, pubjwk));

      testBegin("cupsJWTExport/ImportString(%s)", mldsa_names[i]);
      if ((s = cupsJWTExportString(jwt, CUPS_JWS_FORMAT_COMPACT)) != NULL)
      {
        cups_jwt_t *jwt2 = cupsJWTImportString(s, CUPS_JWS_FORMAT_COMPACT);
					// Imported copy

        testEnd(jwt2 != NULL && cupsJWTGetAlgorithm(jwt2) == mldsa_algs[i] && cupsJWTHasValidSignature(jwt2, pubjwk));
        cupsJWTDelete(jwt2);
        free(s);
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());
      }

      testBegin("cupsJWTHasValidSignature(%s, changed claim)", mldsa_names[i]);
      cupsJWTSetClaimString(jwt, CUPS_JWT_SUB, "jane.user");
      testEnd(!cupsJWTHasValidSignature(jwt, pubjwk));
      cupsJWTSetClaimString(jwt, CUPS_JWT_SUB, "joe.user");

      testBegin("cupsJWTSign(%s, public key)", mldsa_names[i]);
      testEnd(!cupsJWTSign(jwt, mldsa_algs[i], pubjwk));

      testBegin("cupsJWTSign(%s, wrong algorithm)", mldsa_names[i]);
      testEnd(!cupsJWTSign(jwt, mldsa_algs[(i + 1) % 3], jwk));

      cupsJSONDelete(jwk);
      cupsJSONDelete(pubjwk);

      if (mldsa_algs[i] == CUPS_JWA_ML_DSA_44)
      {
        cups_jwt_t *jwt2 = cupsJWTImportString(mldsa_jwt, CUPS_JWS_FORMAT_COMPACT);
					// Example JWT

        testBegin("cupsJWTHasValidSignature(RFC 9964 ML-DSA-44 key)");
        jwk = cupsJSONImportString(mldsa_jwk);
        testEnd(jwt2 != NULL && jwk != NULL && cupsJWTHasValidSignature(jwt2, jwk));
        cupsJSONDelete(jwk);
        cupsJWTDelete(jwt2);
      }
    }

    testBegin("cupsJWTDelete()");
    cupsJWTDelete(jwt);
    testEnd(true);

    for (i = 0; i < (int)(sizeof(examples) / sizeof(examples[0])); i ++)
    {
      testBegin("cupsJWTImportString(\"%s\", CUPS_JWS_FORMAT_COMPACT)", examples[i][0]);
      if ((jwt = cupsJWTImportString(examples[i][0], CUPS_JWS_FORMAT_COMPACT)) != NULL)
      {
        testEnd(true);

        testBegin("cupsJSONImportString(\"%s\")", examples[i][1]);
        if ((jwk = cupsJSONImportString(examples[i][1])) != NULL)
        {
          testEnd(true);
          testBegin("cupsJWTHasValidSignature()");
          testEnd(cupsJWTHasValidSignature(jwt, jwk));
        }
        else
        {
          testEndMessage(false, "%s", cupsGetErrorString());
        }
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());

        jwk = NULL;
      }

      testBegin("cupsJWATExportString(CUPS_JWS_FORMAT_COMPACT)");
      if ((s = cupsJWTExportString(jwt, CUPS_JWS_FORMAT_COMPACT)) != NULL)
      {
	testEnd(true);

        cupsJWTDelete(jwt);

	testBegin("cupsJWATImportString(CUPS_JWS_FORMAT_COMPACT)");
	if ((jwt = cupsJWTImportString(s, CUPS_JWS_FORMAT_COMPACT)) != NULL)
	{
	  testEnd(true);

	  if (jwk)
	  {
	    testBegin("cupsJWTHasValidSignature()");
	    testEnd(cupsJWTHasValidSignature(jwt, jwk));
	  }
	}
	else
	{
	  testEndMessage(false, "%s", cupsGetErrorString());
	}

	free(s);
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());
      }

      testBegin("cupsJWATExportString(CUPS_JWS_FORMAT_JSON)");
      if ((s = cupsJWTExportString(jwt, CUPS_JWS_FORMAT_JSON)) != NULL)
      {
	testEnd(true);

        cupsJWTDelete(jwt);

	testBegin("cupsJWATImportString(CUPS_JWS_FORMAT_JSON)");
	if ((jwt = cupsJWTImportString(s, CUPS_JWS_FORMAT_JSON)) != NULL)
	{
	  testEnd(true);

	  if (jwk)
	  {
	    testBegin("cupsJWTHasValidSignature()");
	    testEnd(cupsJWTHasValidSignature(jwt, jwk));
	  }
	}
	else
	{
	  testEndMessage(false, "%s", cupsGetErrorString());
	}

	free(s);
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());
      }

      cupsJSONDelete(jwk);
      cupsJWTDelete(jwt);
    }

    testBegin("cupsCreateCredentials(xxx-rsa-2048)");
    if (cupsCreateCredentials(/*path*/NULL, /*ca_cert*/false, CUPS_CREDPURPOSE_CLIENT_AUTH | CUPS_CREDPURPOSE_SERVER_AUTH, CUPS_CREDTYPE_RSA_2048_SHA256, CUPS_CREDUSAGE_DEFAULT_TLS, /*organization*/NULL, /*org_unit*/NULL, /*locality*/NULL, /*state_province*/NULL, /*country*/NULL, "xxx-rsa-2048", /*email*/NULL, /*num_alt_names*/0, /*alt_names*/NULL, /*root_name*/NULL, /*expiration_date*/time(NULL) + 86400))
    {
      testEnd(true);

      testBegin("cupsJWTLoadCredentials(xxx-rsa-2048)");
      if ((jwk = cupsJWTLoadCredentials(/*path*/NULL, "xxx-rsa-2048")) != NULL)
      {
	testEnd(true);
	s = cupsJSONExportString(jwk);
	testMessage("jwk=\"%s\"", s);
	free(s);

	testBegin("cupsJWTNew(NULL, NULL)");
	jwt = cupsJWTNew(NULL, NULL);
	testEnd(jwt != NULL);

	testBegin("cupsJWTSetClaimNumber(CUPS_JWT_IAT)");
	cupsJWTSetClaimNumber(jwt, CUPS_JWT_IAT, (double)time(NULL) + 86400.0);
	testEnd(cupsJWTGetClaimNumber(jwt, CUPS_JWT_IAT) > 0.0);

	testBegin("cupsJWTSetClaimString(CUPS_JWT_SUB)");
	cupsJWTSetClaimString(jwt, CUPS_JWT_SUB, "joe.user");
	testEnd(cupsJWTGetClaimString(jwt, CUPS_JWT_SUB) != NULL);

	testBegin("cupsJWTSign(RS256)");
	testEnd(cupsJWTSign(jwt, CUPS_JWA_RS256, jwk));

	testBegin("cupsJWTHasValidSignature(RS256)");
	testEnd(cupsJWTHasValidSignature(jwt, jwk));

        cupsJWTDelete(jwt);
        cupsJSONDelete(jwk);
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());
      }
    }
    else
    {
      testEndMessage(false, "%s", cupsGetErrorString());
    }

    testBegin("cupsCreateCredentials(xxx-ecdsa-p256)");
    if (cupsCreateCredentials(/*path*/NULL, /*ca_cert*/false, CUPS_CREDPURPOSE_CLIENT_AUTH | CUPS_CREDPURPOSE_SERVER_AUTH, CUPS_CREDTYPE_ECDSA_P256_SHA256, CUPS_CREDUSAGE_DEFAULT_TLS, /*organization*/NULL, /*org_unit*/NULL, /*locality*/NULL, /*state_province*/NULL, /*country*/NULL, "xxx-ecdsa-p256", /*email*/NULL, /*num_alt_names*/0, /*alt_names*/NULL, /*root_name*/NULL, /*expiration_date*/time(NULL) + 86400))
    {
      testEnd(true);

      testBegin("cupsJWTLoadCredentials(xxx-ecdsa-p256)");
      if ((jwk = cupsJWTLoadCredentials(/*path*/NULL, "xxx-ecdsa-p256")) != NULL)
      {
	testEnd(true);
	s = cupsJSONExportString(jwk);
	testMessage("jwk=\"%s\"", s);
	free(s);

	testBegin("cupsJWTNew(NULL, NULL)");
	jwt = cupsJWTNew(NULL, NULL);
	testEnd(jwt != NULL);

	testBegin("cupsJWTSetClaimNumber(CUPS_JWT_IAT)");
	cupsJWTSetClaimNumber(jwt, CUPS_JWT_IAT, (double)time(NULL) + 86400.0);
	testEnd(cupsJWTGetClaimNumber(jwt, CUPS_JWT_IAT) > 0.0);

	testBegin("cupsJWTSetClaimString(CUPS_JWT_SUB)");
	cupsJWTSetClaimString(jwt, CUPS_JWT_SUB, "joe.user");
	testEnd(cupsJWTGetClaimString(jwt, CUPS_JWT_SUB) != NULL);

	testBegin("cupsJWTSign(ES256)");
	testEnd(cupsJWTSign(jwt, CUPS_JWA_ES256, jwk));

	testBegin("cupsJWTHasValidSignature(ES256)");
	testEnd(cupsJWTHasValidSignature(jwt, jwk));

        cupsJWTDelete(jwt);
        cupsJSONDelete(jwk);
      }
      else
      {
        testEndMessage(false, "%s", cupsGetErrorString());
      }
    }
    else
    {
      testEndMessage(false, "%s", cupsGetErrorString());
    }

    if (!testsPassed)
      return (1);
  }
  else
  {
    // Try loading JWT string on the command-line...
    cups_json_t	*jwks = NULL;		// JWT Key Set, if any

    for (i = 1; i < argc; i ++)
    {
      if (!strncmp(argv[i], "https://", 8))
      {
        if ((jwks = cupsJSONImportURL(argv[i], NULL)) == NULL)
        {
	  fprintf(stderr, "%s: %s\n", argv[i], cupsGetErrorString());
	  return (1);
        }
      }
      else if (!access(argv[i], R_OK))
      {
        if ((jwks = cupsJSONImportFile(argv[i])) == NULL)
        {
	  fprintf(stderr, "%s: %s\n", argv[i], cupsGetErrorString());
	  return (1);
        }
      }
      else
      {
        if (argv[i][0] == '{')
	  jwt = cupsJWTImportString(argv[i], CUPS_JWS_FORMAT_JSON);
        else
	  jwt = cupsJWTImportString(argv[i], CUPS_JWS_FORMAT_COMPACT);

	if (!jwt)
	{
	  fprintf(stderr, "%s: %s\n", argv[i], cupsGetErrorString());
	  return (1);
	}

        cups_json_t	*claims = cupsJWTGetClaims(jwt);
					// All claims
        cups_json_t	*headers = cupsJWTGetHeaders(jwt);
					// All JOSE headers
        char		*temp;		// Temporary string
	const char	*aud = cupsJWTGetClaimString(jwt, CUPS_JWT_AUD);
					// Audience
	const char	*iss = cupsJWTGetClaimString(jwt, CUPS_JWT_ISS);
					// Issuer
	const char	*jti = cupsJWTGetClaimString(jwt, CUPS_JWT_JTI);
					// JWT ID
	const char	*name = cupsJWTGetClaimString(jwt, CUPS_JWT_NAME);
					// Display name
	const char	*sub = cupsJWTGetClaimString(jwt, CUPS_JWT_SUB);
					// Subject (username/ID)
	double		iat = cupsJWTGetClaimNumber(jwt, CUPS_JWT_IAT);
					// Issue time
	double		exp = cupsJWTGetClaimNumber(jwt, CUPS_JWT_EXP);
					// Expiration time
	double		nbf = cupsJWTGetClaimNumber(jwt, CUPS_JWT_NBF);
					// Not before time
	char		date[256];	// Date

	if (iss)
	  printf("Issuer: %s\n", iss);
	if (name)
	  printf("Display Name: %s\n", name);
	if (sub)
	  printf("Subject: %s\n", sub);
	if (aud)
	  printf("Audience: %s\n", aud);
	if (jti)
	  printf("JWT ID: %s\n", jti);
	if (iat > 0.0)
	  printf("Issued On: %s\n", httpGetDateString((time_t)iat, date, sizeof(date)));
	if (exp > 0.0)
	  printf("Expires On: %s\n", httpGetDateString((time_t)exp, date, sizeof(date)));
	if (nbf > 0.0)
	  printf("Not Before: %s\n", httpGetDateString((time_t)nbf, date, sizeof(date)));
        printf("Valid: %s\n", jwks ? (cupsJWTHasValidSignature(jwt, jwks) ? "yes" : "no") : "unknown");

        if ((temp = cupsJSONExportString(headers)) != NULL)
        {
          printf("\njose=%s\n", temp);
          free(temp);
	}

        if ((temp = cupsJSONExportString(claims)) != NULL)
        {
          printf("\nclaims=%s\n", temp);
          free(temp);
	}

        cupsJWTDelete(jwt);
      }
    }
  }

  return (0);
}
