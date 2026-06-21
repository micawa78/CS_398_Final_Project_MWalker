Michael Walker
CS 398, Algorithms, Spring 2026

Final Project

This is my final Algorithms project.

It implements constant-time searchng using a recursive descent through a pointer-indexed trie.

The algorithm is dual-usage; it is both used to build the trie, one search string at a time, and also search for strings within the existing structure.  The only real difference is the memory allocation used during the build process.

The search itself is blindingly fast. I tried mesuring it, but I lacked a timer function with a fine enough granularity to be able to time it.  It's darned near instant.

The testing process is a bit wonky, when using randomized testing.  There are a number of variables: the maximum length of the words utilized; the number of sample words added to the search trie, the number of searches conducted, whether or not to utilize partial matches, and several other things.  If the tree is too sparsely populated, then the chances of finding a randomly-chosen word in it are nearly zero, which doesn't illustrate the usefulness very well.   But if you add too many randomly-generated "words" to the structure, it drives the probability of a "hit" close to 100%, which is almost as poor at showing off its abilities.

From my testing, I settled on a "word length" of 3 characters, which seemed a little small, until you realize that 3 to the 26th power is 17,576 possibilities.  Exponentiation grows quickly.

So the result is a C program that should compile and run portably on Linux, Mac and Windows.  I've included the source code, of course.  I've also zipped up an executable which is compiled for Mac, OS 11 or greater.  It can be easily run from the command line, for example:

    ./search <number>

- where <number> is the number of searches you wish it to perform.  Somewhere between 200 and 400 usually shows off well; much less and the hit rates sink due to a sparse trie, and much more than that, and the hit rates approach 100% because the trie is fully populated.

Future directions:

I think this algorithm has some real possibiities.  I'm excited about instrumenting it and possibly being able to prove the concept of performance that is better than O(1), somethig that is generally considered impossible today.

Michael
