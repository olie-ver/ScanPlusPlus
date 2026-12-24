Okay so this is a little bit confusing how these tests are structured, but this is how it works:
There are a few problems I need to tackle: 
1. Test++ doesn't let you redirect input via the command line (I should probably update it to allow that)
2. Other than S_TEST, Test++ doesn't give any guarantee the order in which tests will run

The first issue is definitely a problem because I don't want to manually type in every input myself
The second issue is more subtle, but the crux is that some tests require certain inputs to be tested on
but because there isn't a guarantee when they'll run, it's difficult to properly pass in the correct input 
via a file. 

So the solution I've come up with is to create one iscanner in one header file, make it global, then put each test 
into a header file as well (this comes with some breaks, so I need to change Test++ MAKE_UNIQUE macro).
Then I create one S_TEST in an implementation file to control when each test will run.

Then the Makefile will compile the tests, stop execution, rerun it, then redirect input from a file into the
executable! That way I can run all tests at once and see their results, while maintaining a little bit of independence
from each test. 