/*
 * FILE:    mxgridref.cpp
 * 
 * PROJECT: MidnightEngine
 * 
 * CREATED: 
 * 
 * AUTHOR:  Chris Wild
 * 
 * Copyright 2011 Chilli Hugger. All rights reserved.
 * 
 * PURPOSE: 
 * 
 * 
 */

#include "../baseinc/tme_internal.h"



namespace tme {

    const loc_t loc_t::ZERO(0, 0);
    const loc_t loc_t::INVALID(-1, -1);

    // Table to work out directions
    s32 mxgridref::DirectionLookTable[] = {
        0,-1,        // DR_NORTH,
        1,-1,        // DR_NORTHEAST,
        1,0,        // DR_EAST,
        1,1,        // DR_SOUTHEAST,
        0,1,        // DR_SOUTH,
        -1,1,        // DR_SOUTHWEST,
        -1,0,        // DR_WEST,
        -1,-1        // DR_NORTHWEST,
    };

    mxgridref::mxgridref()
    {
        x=y=0;
    }

    mxgridref::mxgridref( u32 x, u32 y )
    {
        this->x = x;
        this->y = y;
    }

    mxgridref::mxgridref( loc_t loc )
    {
        this->x = loc.x;
        this->y = loc.y;
    }

    mxgridref::~mxgridref()
    {
    }
    
    //
    // METHOD:    DirFromHere
    //            Returns the direction enum of the location being looked at
    // 
    // PARAMS:    loc            location looking at
    // 
    // REMARKS:    
    //
    // RETURNS:    mxdir_t
    //
    mxdir_t mxgridref::DirFromHere ( const mxgridref& loc ) const
    {
        int dx = loc.x-x;
        if ( dx ) dx = SIGN(dx);
        int dy = loc.y-y;
        if ( dy ) dy = SIGN(dy);
        int dir = 0;

        for ( u32 ii=0; ii<NUMELE(DirectionLookTable);ii+=2,dir++) {
            if ( (DirectionLookTable[ii] == dx) && (DirectionLookTable[ii+1] == dy) )
                return (mxdir_t) dir ;
        }
        return DR_NORTH ;
    }

    // METHOD:    AddDirection
    //            Adds one grid reference in the direction given
    // 
    // PARAMS:    dir            direction
    // 
    // REMARKS:    
    //
    // RETURNS:    none
    //
    void mxgridref::AddDirection( mxdir_t dir )
    {
    int offset;
        offset = dir * 2;
        y += DirectionLookTable[offset+1];
        x += DirectionLookTable[offset];
    }

    //
    // METHOD:    operator +
    //            Adds one grid reference in the direction given
    //            and returns a new reference
    // 
    // PARAMS:    dir            direction
    // 
    // REMARKS:    
    //
    // RETURNS:    mxgridref - new grid reference
    //
    mxgridref mxgridref::operator + ( mxdir_t dir )
    { 
    mxgridref loc;
        loc = *this;
        loc += dir ;
        return loc ;
    }

    
    archive& mxgridref::Serialize ( archive& ar )
    { 
        if ( ar.IsStoring() ) {
            ar << x ; 
            ar << y ; 
        }else{
            ar >> x ; 
            ar >> y ; 
        }
        return ar; 
    }


    //
    // METHOD:    operator - 
    //            returns a value which is used as the distance between two references
    // 
    // PARAMS:    loc            grid reference to calc distance from
    // 
    // REMARKS:    it is not mathematically correct ie: Pythagoras
    //
    // RETURNS:    s32 - distance
    //
    s32 mxgridref::operator- ( const mxgridref& loc )
    {
    s32 high, low;
        high = ABS((s32)x - (s32)loc.x);
        low = ABS((s32)y - (s32)loc.y);
        high += low;
        return high;
    }

    //
    // METHOD:    IsNear
    //            checks is another grid reference this square or one of the eight around it
    //
    // PARAMS:    loc            grid reference to compare against
    //
    // RETURNS:    true/false
    //
    bool mxgridref::IsNear ( const mxgridref& loc ) const
    {
        return ABS((s32)x - (s32)loc.x) <= 1 && ABS((s32)y - (s32)loc.y) <= 1;
    }

    //
    // METHOD:    SquaresBetween
    //            counts the squares passed over on the way to another grid reference
    //
    // PARAMS:    loc            grid reference to compare against
    //
    // RETURNS:    0 for this square and the eight around it
    //
    s32 mxgridref::SquaresBetween ( const mxgridref& loc ) const
    {
        return std::max<s32>(std::max<s32>(ABS((s32)x - (s32)loc.x), ABS((s32)y - (s32)loc.y)) - 1, 0);
    }

    //
    // METHOD:    operator ==
    //            checks is this grid reference the same as another
    // 
    // PARAMS:    loc            grid reference to compare against
    // 
    // REMARKS:    
    //
    // RETURNS:    true/false
    //
    bool mxgridref::operator == ( const mxgridref& loc ) const
    {
        return (loc.x==x) && (loc.y==y) ;
    }

    //
    // METHOD:    operator ==
    //            checks is this grid reference different from another
    // 
    // PARAMS:    loc            grid reference to compare against
    // 
    // REMARKS:    
    //
    // RETURNS:    true/false
    //
    bool mxgridref::operator != ( const mxgridref& loc ) const
    {
        return (loc.x!=x) || (loc.y!=y) ;
    }

}
// namespace tme


