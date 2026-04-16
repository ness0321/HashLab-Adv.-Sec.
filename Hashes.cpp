#include "Hashes.h"

#include "Random.h"

#include <stdio.h>
#include <stdlib.h>
//#include <stdint.h>
#include <assert.h>
//#include <emmintrin.h>
//#include <xmmintrin.h>


void print_key(const void *key, int len) {

	/* prints out the key in hex for debugging */
	printf("Len: %d Data: ", len);
	int i = 0;
	uint8_t *data = (uint8_t*)key;
	for (i = 0; i < len; i++) {
		printf("%02x ", data[i]);

	}
	printf("\n");
	fflush(stdout);
}

// does bitwise rotation with circular shifting where any blocks that fall off in the shifting
// are wraped back around to the right
static inline uint32_t rotateLength32(uint32_t x, int8_t r){

	return (x << r) | (x >> (32 - r));
}

//best hash in the whole world
void StudentHash(const void * key, int len, uint32_t seed, void * out) {
    

	/************************************************
	* change LOG to 1 if you want to print logs...  *
	* ... but remember that printing to the console *
	* is EXTREMELY slow!                            *
	************************************************/
	#define LOG 0 // set to 1 to print logs -- 0 to disable
	//uint32_t digest = 0xdeadbeef; // initial value for hash

	/*******************************************************
	* uncomment the next line to see the key value in hex  *
	*******************************************************/
	// print_key(key, len);

    // some initialization stuff (some is usually done in preprocessor, but 
	// this is for smhasher)

	// data is an array of the bytes to be hashed in case you want it

	// going to use the seed and length to make sure we have a different lengths in different starts 
	// for some randomization this is the seed XOR with the length times a random chosen prime number

	uint32_t digest = seed ^ (len * 0xcc9e2d51);


    	const uint8_t* data = (const uint8_t*) key;

	// u32data is the data bytes but in an array of unsigned 32-bit values,
	// i.e., it allows you to access four bytes at a time instead of one by one
	const uint32_t* u32data = (const uint32_t*) key;

    	int CHUNK_SIZE = 4;
	unsigned int idx = len / CHUNK_SIZE; // what chunk are we on?


	// new loop I am using which takes 4 byte chunks and then multiplies by random prime numbers
	// and rotates by random length bits.

	for (int i = 0; i < idx; ++i){

		uint32_t k = u32data[i]; // grab the 4 bytes

		k *= 0xcc9e2d51; // multiply by large prime number
		k = rotateLength32(k, 17); // rotate by 17 bits
		k *= 0x1b873593; // multiply by large prime number

		digest ^= k; // XOR K into the digest
		digest = rotateLength32(digest, 7); // rotate the digest by 7 bits
		digest = (digest * 0x9e3779b9) + 0xbb67ae85; // transform the digest by the golden ration and prime number

	}

	// adds padding to the end with what should be the remaining 1-3 bytes
	uint32_t k1 = 0;

	const uint8_t * tail = (const uint8_t*)(data + idx * 4);

	// this handles any tail to the digest by taking however many bytes are left and does the same 
	// scrambling as in the above for loop and XORs them into the final digest.
	switch(len & 3) {

		case 3: k1 ^= tail[2] << 16;
		case 2: k1 ^= tail[1] << 8;
		case 1: k1 ^= tail[0];
			k1 *= 0xcc9e2d51;
			k1 = rotateLength32(k1,15);
			k1 *= 0x1b873593;
			digest ^= k1;
	};

	// mixes the bits at the end for following the strict avalanche critirion. with multiplications and rotations
	digest ^= len; // we XOR length
	digest ^= digest >> 15; // XOR shift by 15 bits
	digest *= 0x85ebca6b; // we multiply by a large prime number
	digest ^= rotateLength32(digest, 14); // rotate around 14 bits
	digest *= 0xc2b2ae35; // one more multiply by a large prime number
	digest ^= digest >> 13; // then one last XOR shift by 13 bits



	// for every chunk of four bytes, XOR each chunk on top of the previous digest
	//while (idx < (len / CHUNK_SIZE))
	//{
		// print idx and current values to stdout as hexadecimal
		// WARNING: printing to stdout is SLOW!
		//if (LOG) { printf("digest: %08x - idx %u - %08x (printing is slow!)\n", digest, idx, u32data[idx]); }

		/****************************************************
		 * COMBINE step -- combine input with current state *
		 ***************************************************/
		// XOR current digest with current chunk of u32data[idx]
		//digest = digest ^ u32data[idx];

		/**********************************************************
		 * MIX step -- randomize the state somehow (e.g., rotate) *
		 *********************************************************/
		
		// adding something here may help reduce collisions...

		/*****************************
		 * PREPARE for next chunk... *
		 ****************************/
		//idx = idx + 1; // increment idx for next chunk
	//}

	// smhasher pads data with zeros to multiples of 32-bits,
	// so we know that the input will always end on a chunk
	// (i.e., there won't be any straggler bytes).
	// ... this means we're done!
	
    *(uint32_t*)out = digest;

}

//----------------------------------------------------------------------------
// fake / bad hashes

void BadHash ( const void * key, int len, uint32_t seed, void * out )
{
  uint32_t h = seed;

  const uint8_t * data = (const uint8_t*)key;

  for(int i = 0; i < len; i++)
  {
    h ^= h >> 3;
    h ^= h << 5;
    h ^= data[i];
  }

  *(uint32_t*)out = h;
}

void sumhash ( const void * key, int len, uint32_t seed, void * out )
{
  uint32_t h = seed;

  const uint8_t * data = (const uint8_t*)key;

  for(int i = 0; i < len; i++)
  {
    h += data[i];
  }

  *(uint32_t*)out = h;
}

void sumhash32 ( const void * key, int len, uint32_t seed, void * out )
{
  uint32_t h = seed;

  const uint32_t * data = (const uint32_t*)key;

  for(int i = 0; i < len/4; i++)
  {
    h += data[i];
  }

  *(uint32_t*)out = h;
}

void DoNothingHash ( const void *, int, uint32_t, void * )
{
}

//-----------------------------------------------------------------------------
// One-byte-at-a-time hash based on Murmur's mix

uint32_t MurmurOAAT ( const void * key, int len, uint32_t seed )
{
  const uint8_t * data = (const uint8_t*)key;

  uint32_t h = seed;

  for(int i = 0; i < len; i++)
  {
    h ^= data[i];
    h *= 0x5bd1e995;
    h ^= h >> 15;
  }

  return h;
}

void MurmurOAAT_test ( const void * key, int len, uint32_t seed, void * out )
{
	*(uint32_t*)out = MurmurOAAT(key,len,seed);
}

//----------------------------------------------------------------------------

void FNV ( const void * key, int len, uint32_t seed, void * out )
{
  unsigned int h = seed;

  const uint8_t * data = (const uint8_t*)key;

  h ^= BIG_CONSTANT(2166136261);

  for(int i = 0; i < len; i++)
  {
    h ^= data[i];
    h *= 16777619;
  }

  *(uint32_t*)out = h;
}

//-----------------------------------------------------------------------------

uint32_t x17 ( const void * key, int len, uint32_t h ) 
{
  const uint8_t * data = (const uint8_t*)key;
    
  for(int i = 0; i < len; ++i) 
  {
        h = 17 * h + (data[i] - ' ');
    }

    return h ^ (h >> 16);
}

//-----------------------------------------------------------------------------

void Bernstein ( const void * key, int len, uint32_t seed, void * out ) 
{
  const uint8_t * data = (const uint8_t*)key;
    
  for(int i = 0; i < len; ++i) 
  {
        seed = 33 * seed + data[i];
    }

  *(uint32_t*)out = seed;
}

//-----------------------------------------------------------------------------
// Crap8 hash from http://www.team5150.com/~andrew/noncryptohashzoo/Crap8.html

uint32_t Crap8( const uint8_t *key, uint32_t len, uint32_t seed ) {
  #define c8fold( a, b, y, z ) { p = (uint32_t)(a) * (uint64_t)(b); y ^= (uint32_t)p; z ^= (uint32_t)(p >> 32); }
  #define c8mix( in ) { h *= m; c8fold( in, m, k, h ); }

  const uint32_t m = 0x83d2e73b, n = 0x97e1cc59, *key4 = (const uint32_t *)key;
  uint32_t h = len + seed, k = n + len;
  uint64_t p;

  while ( len >= 8 ) { c8mix(key4[0]) c8mix(key4[1]) key4 += 2; len -= 8; }
  if ( len >= 4 ) { c8mix(key4[0]) key4 += 1; len -= 4; }
  if ( len ) { c8mix( key4[0] & ( ( 1 << ( len * 8 ) ) - 1 ) ) }
  c8fold( h ^ k, n, k, k )
  return k;
}

void Crap8_test ( const void * key, int len, uint32_t seed, void * out )
{
  *(uint32_t*)out = Crap8((const uint8_t*)key,len,seed);
}
