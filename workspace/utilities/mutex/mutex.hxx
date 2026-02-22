#pragma once

namespace mutex {
    class shared_mutex {
    private:
        SRWLOCK m_srw = SRWLOCK_INIT;

    public:
        void lock( ) {
            AcquireSRWLockExclusive( &m_srw );
        }

        void unlock( ) {
            ReleaseSRWLockExclusive( &m_srw );
        }

        void lock_shared( ) {
            AcquireSRWLockShared( &m_srw );
        }

        void unlock_shared( ) {
            ReleaseSRWLockShared( &m_srw );
        }
    };
}